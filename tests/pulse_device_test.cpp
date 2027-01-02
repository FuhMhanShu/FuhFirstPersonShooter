#include "../src/pulse_device.hpp"
#include "../src/device_feedback.hpp"
#include <string_view>

#include <cstdlib>
#include <iostream>

using nachtsignal::PulseDevice;
using Pulse = PulseDevice::PulseResult;
using Charge = PulseDevice::ChargeResult;

#define CHECK(condition) do { if (!(condition)) { std::cerr << __FILE__ << ':' << __LINE__ << ": " #condition << '\n'; return EXIT_FAILURE; } } while (false)

int main() {
    PulseDevice device;
    CHECK(device.energy() == PulseDevice::capacity && device.emitted() == 0);
    CHECK(device.beginCharge() == Charge::Full);
    CHECK(device.pulse() == Pulse::Emitted);
    CHECK(device.energy() == PulseDevice::capacity - 1);
    CHECK(device.pulse() == Pulse::Recovering);
    CHECK(device.beginCharge() == Charge::Recovering);
    device.advance(-100);
    CHECK(device.recoveryRemaining() == PulseDevice::recoveryTicks);
    device.advance(PulseDevice::recoveryTicks - 1);
    CHECK(device.pulse() == Pulse::Recovering);
    device.advance();
    CHECK(device.pulse() == Pulse::Emitted);
    for (int i = 2; i < PulseDevice::capacity; ++i) {
        device.advance(PulseDevice::recoveryTicks);
        CHECK(device.pulse() == Pulse::Emitted);
    }
    device.advance(PulseDevice::recoveryTicks);
    CHECK(device.energy() == 0 && device.emitted() == PulseDevice::capacity);
    CHECK(device.pulse() == Pulse::Empty);
    CHECK(device.beginCharge() == Charge::Started);
    device.advance(PulseDevice::chargeTicks - 1);
    CHECK(device.pulse() == Pulse::Charging);
    CHECK(device.beginCharge() == Charge::AlreadyCharging);
    CHECK(device.energy() == 0 && device.chargeRemaining() == 1);
    device.advance();
    CHECK(device.energy() == PulseDevice::capacity);
    CHECK(device.pulse() == Pulse::Emitted);
    CHECK(device.emitted() == PulseDevice::capacity + 1);

    // Chunked simulation steps and replay lead to the same resource state.
    PulseDevice single, chunked;
    CHECK(single.pulse() == chunked.pulse());
    for (int i = 0; i < PulseDevice::recoveryTicks; ++i) single.advance();
    chunked.advance(PulseDevice::recoveryTicks);
    CHECK(single.beginCharge() == chunked.beginCharge());
    for (int i = 0; i < PulseDevice::chargeTicks; ++i) single.advance();
    chunked.advance(PulseDevice::chargeTicks);
    CHECK(single.energy() == chunked.energy() && single.emitted() == chunked.emitted());
    // The sound adapter follows resource transitions, not raw input count.
    using namespace nachtsignal;
    PulseDevice feedback;
    CHECK(requestCharge(feedback) == DeviceCue::None);
    for (int i = 0; i < PulseDevice::capacity; ++i) {
        CHECK(requestPulse(feedback) == DeviceCue::Pulse);
        CHECK(requestPulse(feedback) == DeviceCue::None);
        for (int tick = 0; tick < PulseDevice::recoveryTicks; ++tick)
            CHECK(advanceDevice(feedback) == DeviceCue::None);
    }
    CHECK(requestPulse(feedback) == DeviceCue::Empty);
    CHECK(requestCharge(feedback) == DeviceCue::Charge);
    CHECK(requestCharge(feedback) == DeviceCue::None);
    CHECK(requestPulse(feedback) == DeviceCue::None);
    for (int tick = 1; tick < PulseDevice::chargeTicks; ++tick)
        CHECK(advanceDevice(feedback) == DeviceCue::None);
    CHECK(advanceDevice(feedback) == DeviceCue::Ready);
    CHECK(advanceDevice(feedback) == DeviceCue::None);
    CHECK(feedback.energy() == PulseDevice::capacity);
    CHECK(std::string_view(cueName(DeviceCue::Pulse)) == "device.pulse");
    CHECK(std::string_view(cueName(DeviceCue::Charge)) == "device.charge");
    CHECK(std::string_view(cueName(DeviceCue::Ready)) == "device.ready");
    CHECK(std::string_view(cueName(DeviceCue::Empty)) == "device.empty");
    CHECK(cueName(DeviceCue::None) == nullptr);

    // Pointer and fallback keyboard input share the same state and audio cues.
    PulseDevice input;
    CHECK(requestDeviceCommand(input, "key.w") == DeviceCue::None);
    CHECK(requestDeviceCommand(input, "pointer.secondary") == DeviceCue::None);
    CHECK(requestDeviceCommand(input, "pointer.primary") == DeviceCue::Pulse);
    CHECK(requestDeviceCommand(input, "key.f") == DeviceCue::None);
    CHECK(input.energy() == PulseDevice::capacity - 1 && input.emitted() == 1);
    input.advance(PulseDevice::recoveryTicks);
    CHECK(requestDeviceCommand(input, "key.f") == DeviceCue::Pulse);
    CHECK(requestDeviceCommand(input, "pointer.primary") == DeviceCue::None);
    input.advance(PulseDevice::recoveryTicks);
    CHECK(requestDeviceCommand(input, "key.r") == DeviceCue::Charge);
    CHECK(requestDeviceCommand(input, "pointer.primary") == DeviceCue::None);
    CHECK(input.emitted() == 2);
    input.advance(PulseDevice::chargeTicks);
    CHECK(input.energy() == PulseDevice::capacity);
    std::cout << "Pulse device tests passed\n";
    return EXIT_SUCCESS;
}

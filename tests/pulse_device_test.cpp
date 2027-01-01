#include "../src/pulse_device.hpp"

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
    std::cout << "Pulse device tests passed\n";
    return EXIT_SUCCESS;
}

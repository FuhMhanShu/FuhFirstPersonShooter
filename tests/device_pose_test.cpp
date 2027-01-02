#include "../src/device_pose.hpp"

#include <iostream>

int main() {
    using namespace nachtsignal;
    using Pulse = PulseDevice::PulseResult;
    using Charge = PulseDevice::ChargeResult;
    PulseDevice device;

    // Fail explicitly even when NDEBUG is set. A pose is strictly a derived
    // value: no repeated input, paused tick or large advance can reset it.
    if (devicePoseFrame(device) != 0 || device.beginCharge() != Charge::Full ||
        devicePoseFrame(device) != 0) return 1;
    for (int shot = 0; shot < PulseDevice::capacity; ++shot) {
        if (device.pulse() != Pulse::Emitted || device.energy() != PulseDevice::capacity - 1 - shot)
            return 1;
        for (int elapsed = 0; elapsed < PulseDevice::recoveryTicks; ++elapsed) {
            const std::size_t expected = 1 + elapsed / 3;
            if (devicePoseFrame(device) != expected || device.pulse() != Pulse::Recovering ||
                device.beginCharge() != Charge::Recovering || devicePoseFrame(device) != expected) return 1;
            device.advance(0);
            device.advance(-3);
            if (devicePoseFrame(device) != expected) return 1;
            device.advance();
        }
        if (devicePoseFrame(device) != (device.energy() ? readyPose : emptyPose)) return 1;
    }
    if (device.pulse() != Pulse::Empty || devicePoseFrame(device) != emptyPose ||
        device.beginCharge() != Charge::Started) return 1;
    for (int elapsed = 0; elapsed < PulseDevice::chargeTicks; ++elapsed) {
        const std::size_t expected = 5 + elapsed / 9;
        if (devicePoseFrame(device) != expected || device.energy() != 0 ||
            device.pulse() != Pulse::Charging || device.beginCharge() != Charge::AlreadyCharging ||
            devicePoseFrame(device) != expected) return 1;
        device.advance();
    }
    if (devicePoseFrame(device) != readyPose || device.energy() != PulseDevice::capacity ||
        device.emitted() != PulseDevice::capacity) return 1;
    // A partial refill and a single large fixed-step advance lead to the
    // same state without banked time; a new ECS device is always ready.
    if (device.pulse() != Pulse::Emitted) return 1;
    device.advance(100);
    if (devicePoseFrame(device) != readyPose || device.beginCharge() != Charge::Started) return 1;
    device.advance(100);
    if (devicePoseFrame(device) != readyPose || device.energy() != PulseDevice::capacity) return 1;
    if (device.pulse() != Pulse::Emitted || devicePoseFrame(PulseDevice{}) != readyPose) return 1;
    if (devicePoses.size() != 12) return 1;
    std::cout << "All 12 recovery and 54 charge tick boundaries, blocked input, empty and reset passed\n";
    return 0;
}

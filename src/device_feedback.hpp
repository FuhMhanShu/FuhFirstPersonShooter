#pragma once

#include "pulse_device.hpp"

namespace nachtsignal {

/// Game-owned feedback events, independent of sound playback or rendering.
enum class DeviceCue { None, Pulse, Charge, Ready, Empty };

constexpr const char* cueName(DeviceCue cue) noexcept {
    switch (cue) {
        case DeviceCue::Pulse: return "device.pulse";
        case DeviceCue::Charge: return "device.charge";
        case DeviceCue::Ready: return "device.ready";
        case DeviceCue::Empty: return "device.empty";
        case DeviceCue::None: return nullptr;
    }
    return nullptr;
}

/// A blocked pulse during recovery or charging intentionally has no sound.
inline DeviceCue requestPulse(PulseDevice& device) noexcept {
    const auto result = device.pulse();
    if (result == PulseDevice::PulseResult::Emitted) return DeviceCue::Pulse;
    if (result == PulseDevice::PulseResult::Empty) return DeviceCue::Empty;
    return DeviceCue::None;
}

inline DeviceCue requestCharge(PulseDevice& device) noexcept {
    return device.beginCharge() == PulseDevice::ChargeResult::Started ? DeviceCue::Charge : DeviceCue::None;
}

/// Emit ready only at the actual charging boundary, never on an idle tick.
inline DeviceCue advanceDevice(PulseDevice& device) noexcept {
    const bool charging = device.chargeRemaining() > 0;
    device.advance();
    return charging && device.chargeRemaining() == 0 ? DeviceCue::Ready : DeviceCue::None;
}
} // namespace nachtsignal

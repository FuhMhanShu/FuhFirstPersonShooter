#pragma once

#include "pulse_device.hpp"

#include <array>
#include <cstddef>

namespace nachtsignal {

/// Authored KAL-6 poses, not a second animation clock. The engine already
/// selects a model frame and a FigureView yaw. Roll is about the instrument's
/// centre in model space; lift is in the existing model-space units.
struct DevicePose {
    float roll;
    float lift;
    float turn;
};

inline constexpr std::size_t readyPose = 0;
inline constexpr std::size_t recoveryFirstPose = 1;
inline constexpr std::size_t recoveryPoseCount = 4;
inline constexpr std::size_t chargeFirstPose = recoveryFirstPose + recoveryPoseCount;
inline constexpr std::size_t chargePoseCount = 6;
inline constexpr std::size_t emptyPose = chargeFirstPose + chargePoseCount;
inline constexpr std::array<DevicePose, emptyPose + 1> devicePoses{{
    // Ready: exactly the FPS-03C pose.
    {0.f, 0.f, .38f},
    // Accepted pulse: short upward kick, settle, small return.
    {.10f, .045f, .46f}, {.075f, .032f, .43f},
    {-.035f, -.015f, .35f}, {.025f, .012f, .40f},
    // Charge: lower and turn the held diagnostic instrument, then return.
    // Both gloves follow the same rigid instrument; no skeletal deformation.
    {-.08f, -.035f, .55f}, {-.16f, -.065f, .72f},
    {-.22f, -.085f, .90f}, {-.18f, -.075f, .72f},
    {-.09f, -.040f, .58f}, {-.035f, -.015f, .45f},
    // Empty remains slightly lowered until an accepted charge.
    {-.05f, -.035f, .41f}
}};

static_assert(PulseDevice::recoveryTicks % recoveryPoseCount == 0);
static_assert(PulseDevice::chargeTicks % chargePoseCount == 0);

/// Exact fixed-tick ownership remains in PulseDevice. Failed or repeated
/// commands cannot restart a pose; a recreated device naturally starts ready.
inline std::size_t devicePoseFrame(const PulseDevice& device) noexcept {
    if (device.chargeRemaining() > 0) {
        const auto elapsed = PulseDevice::chargeTicks - device.chargeRemaining();
        return chargeFirstPose + std::size_t(elapsed) / (PulseDevice::chargeTicks / chargePoseCount);
    }
    if (device.recoveryRemaining() > 0) {
        const auto elapsed = PulseDevice::recoveryTicks - device.recoveryRemaining();
        return recoveryFirstPose + std::size_t(elapsed) / (PulseDevice::recoveryTicks / recoveryPoseCount);
    }
    return device.energy() == 0 ? emptyPose : readyPose;
}

} // namespace nachtsignal

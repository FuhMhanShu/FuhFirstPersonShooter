#pragma once

#include "station_models.hpp"
#include "device_pose.hpp"

#include <fuhgame/hud/game_hud.hpp>

namespace nachtsignal {

inline constexpr char deviceModelName[] = "kal-6-handheld-diagnostics";

/// Original industrial signal instrument and insulated work gloves. Geometry
/// is authored directly in model space: the diagnostic screen faces the user
/// (-Z), the two sensor caps point away (+Z) and the cuffs leave the lower
/// edge. The box API and mesh concatenation are the same as the station
/// models. No world entity, collider, targeting geometry or new renderer.
inline fuhgame::project::ModelMesh deviceModel() {
    using namespace fuhgl::render;
    using detail::Vec3;
    using fuhgl::math::Vec4;
    MeshData mesh;

    const Vec3 shell{.12f, .18f, .23f}, metal{.37f, .49f, .54f};
    const Vec3 safety{.95f, .53f, .12f}, recess{.035f, .10f, .14f};
    const Vec3 signal{.09f, .84f, .91f};
    const Vec3 glove{.28f, .25f, .20f}, rubber{.085f, .105f, .11f};
    const Vec3 cuff{.17f, .34f, .36f}, seam{.57f, .51f, .36f};
    const auto box = [&](Vec3 half, Vec3 centre, Vec3 colour, float roll = 0.f) {
        auto part = shapes::boxData(half, colour);
        if (roll != 0.f) {
            // Rigid placement of existing mesh data, including its normals.
            // A glove cuff slopes in towards the held instrument.
            const auto rotation = fuhgl::math::rotateZ(roll);
            for (std::size_t i = 0; i < part.vertices.size(); i += MeshData::kFloatsPerVertex) {
                auto* vertex = part.vertices.data() + i;
                const auto point = rotation * Vec4{vertex[0], vertex[1], vertex[2], 1.f};
                const auto normal = rotation * Vec4{vertex[3], vertex[4], vertex[5], 0.f};
                vertex[0] = point.x; vertex[1] = point.y; vertex[2] = point.z;
                vertex[3] = normal.x; vertex[4] = normal.y; vertex[5] = normal.z;
            }
        }
        detail::appendPart(mesh, std::move(part), centre);
    };

    // A broad sensing instrument rather than a conventional weapon profile.
    // Two lateral sensor housings, robust protective rails and a rear display.
    box({.245f,.12f,.25f}, {0.f,.44f,.055f}, shell);
    box({.20f,.052f,.21f}, {0.f,.61f,.07f}, safety);
    box({.18f,.035f,.19f}, {0.f,.30f,.065f}, metal);
    box({.225f,.09f,.025f}, {0.f,.46f,-.21f}, metal);
    box({.176f,.062f,.012f}, {0.f,.466f,-.241f}, recess);
    // Screen graphic consists of physically modelled, raised status bars.
    for (int i = 0; i < 5; ++i)
        box({.018f,.015f + .006f * i,.006f}, {-.12f+.06f*i,.46f,-.257f}, signal);
    box({.13f,.012f,.008f}, {0.f,.36f,-.218f}, safety);
    for (float side : {-1.f,1.f}) {
        box({.055f,.13f,.265f}, {side*.265f,.445f,.055f}, metal);
        box({.030f,.065f,.18f}, {side*.31f,.445f,.025f}, safety);
        box({.10f,.095f,.095f}, {side*.147f,.46f,.34f}, recess);
        box({.075f,.072f,.025f}, {side*.147f,.46f,.45f}, signal);
        box({.075f,.068f,.085f}, {side*.28f,.285f,.025f}, rubber);
    }
    // Both gloves have a cuff, padded palm, four individually separated
    // finger plates and a curled thumb. No skeletal/skin animation yet.
    for (float side : {-1.f,1.f}) {
        const float roll = side * .29f;
        box({.112f,.135f,.105f}, {side*.385f,.075f,-.13f}, cuff, roll);
        box({.118f,.032f,.115f}, {side*.35f,.177f,-.13f}, seam, roll);
        box({.10f,.095f,.095f}, {side*.32f,.25f,-.105f}, glove, roll);
        box({.085f,.06f,.018f}, {side*.32f,.26f,-.209f}, rubber, roll);
        for (int finger = 0; finger < 4; ++finger) {
            const float fingerZ = -.16f + .052f * finger;
            box({.043f,.07f,.021f}, {side*.253f,.315f,fingerZ}, glove, roll);
            box({.033f,.023f,.019f}, {side*.25f,.353f,fingerZ}, seam, roll);
        }
        box({.063f,.038f,.04f}, {side*.21f,.242f,-.15f}, glove, -roll);
    }

    fuhgame::project::ModelMesh model;
    model.name = deviceModelName;
    // Keep the first authored geometry byte-for-byte identical. The existing
    // mesh-frame catalogue stores each small rigid pose; normals are rotated
    // along with positions, while colour/UV/index topology remain unchanged.
    model.frames.push_back(std::move(mesh));
    for (std::size_t frame = 1; frame < devicePoses.size(); ++frame) {
        auto posed = model.frames.front();
        const auto& pose = devicePoses[frame];
        const auto rotation = fuhgl::math::rotateZ(pose.roll);
        constexpr float centreY = .30f;
        for (std::size_t i = 0; i < posed.vertices.size(); i += MeshData::kFloatsPerVertex) {
            auto* vertex = posed.vertices.data() + i;
            const auto point = rotation * Vec4{vertex[0], vertex[1] - centreY, vertex[2], 1.f};
            const auto normal = rotation * Vec4{vertex[3], vertex[4], vertex[5], 0.f};
            vertex[0] = point.x; vertex[1] = point.y + centreY + pose.lift; vertex[2] = point.z;
            vertex[3] = normal.x; vertex[4] = normal.y; vertex[5] = normal.z;
        }
        model.frames.push_back(std::move(posed));
    }
    model.materials = {{{shell.x,shell.y,shell.z},"iron"},
                       {{metal.x,metal.y,metal.z},"iron"},
                       {{safety.x,safety.y,safety.z},"plain"},
                       {{signal.x,signal.y,signal.z},"glow"},
                       {{glove.x,glove.y,glove.z},"leather"},
                       {{cuff.x,cuff.y,cuff.z},"cloth"}};
    return model;
}

/// Engine-owned presentation only. The existing bounded Ego HUD viewport
/// excludes the centre and suppresses itself during modal/end states. The
/// model frame and yaw come from the same authoritative fixed-tick state.
inline fuhgame::hud::HudViewModel deviceViewModel(const PulseDevice& device) {
    const auto frame = devicePoseFrame(device);
    return {deviceModelName, frame, devicePoses[frame].turn, .82f, .43f, 1.65f};
}

} // namespace nachtsignal

#pragma once

#include "station_models.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace nachtsignal {

/// Original maintenance-security automaton. Low, wide, visibly mechanical:
/// twin traction pods, a recessed orange sensor array and armoured trunk.
/// Local front is -Z as for the engine's agent orientation. All parts use
/// existing engine box meshes; no external geometry, textures or shader.
inline fuhgame::project::ModelMesh stationSentry() {
    using namespace fuhgl::render;
    using detail::Vec3;
    MeshData mesh;
    const Vec3 shell{.16f, .20f, .24f}, metal{.48f, .54f, .57f};
    const Vec3 dark{.045f, .065f, .08f}, alert{1.f, .25f, .045f};
    const auto box = [&](Vec3 half, Vec3 center, Vec3 color) {
        detail::appendPart(mesh, shapes::boxData(half, color), center);
    };
    for (float side : {-1.f, 1.f}) {
        box({.18f,.13f,.29f}, {side*.32f,.13f,0.f}, dark);
        box({.15f,.065f,.24f}, {side*.32f,.28f,0.f}, metal);
        for (int tread = 0; tread < 5; ++tread)
            box({.17f,.022f,.016f}, {side*.32f,.256f,-.21f+.105f*tread}, shell);
        box({.10f,.26f,.13f}, {side*.27f,.54f,0.f}, shell);
        box({.115f,.08f,.14f}, {side*.27f,.58f,0.f}, metal);
        box({.095f,.18f,.14f}, {side*.47f,.99f,.03f}, shell);
        box({.018f,.12f,.018f}, {side*.47f,1.02f,-.12f}, alert);
    }
    box({.34f,.13f,.21f}, {0.f,.85f,0.f}, dark);
    box({.39f,.23f,.25f}, {0.f,1.10f,0.f}, shell);
    box({.29f,.19f,.025f}, {0.f,1.10f,-.265f}, metal);
    box({.24f,.13f,.027f}, {0.f,1.10f,-.293f}, dark);
    for (int slot = 0; slot < 5; ++slot)
        box({.018f,.095f,.016f}, {-.16f+slot*.08f,1.10f,-.322f}, metal);
    box({.16f,.09f,.14f}, {0.f,1.42f,0.f}, dark);
    box({.32f,.15f,.20f}, {0.f,1.63f,0.f}, shell);
    box({.27f,.083f,.025f}, {0.f,1.63f,-.21f}, dark);
    box({.11f,.039f,.03f}, {0.f,1.63f,-.24f}, alert);
    for (float side : {-1.f, 1.f}) {
        box({.038f,.039f,.029f}, {side*.19f,1.63f,-.24f}, alert);
        box({.035f,.09f,.20f}, {side*.30f,1.63f,0.f}, metal);
    }
    box({.21f,.025f,.14f}, {0.f,1.795f,0.f}, metal);
    fuhgame::project::ModelMesh model;
    model.name = "station-sentry";
    model.frames.push_back(std::move(mesh));
    model.materials = {{{shell.x,shell.y,shell.z}, "iron"},
                       {{metal.x,metal.y,metal.z}, "iron"},
                       {{alert.x,alert.y,alert.z}, "glow"}};
    return model;
}

/** Original shutdown clip: the sensor goes dark immediately and the chassis
 * tips backwards onto its housing. Each pose is a rigid, authored frame of
 * the existing mesh; the host plays the frames once using deathModel.
 * Geometry is lifted to the floor plane at each pose, never below it.
 */
inline fuhgame::project::ModelMesh stationSentryShutdown() {
    auto model = stationSentry();
    const auto standing = model.frames.front();
    model.name = "station-sentry-shutdown";
    model.frames.clear();
    // Unpowered sensors are neutral graphite, not an emissive atlas material.
    model.materials.erase(std::remove_if(model.materials.begin(), model.materials.end(),
        [](const auto& rule) { return rule.material == "glow"; }), model.materials.end());
    model.materials.push_back({{.045f,.065f,.08f}, "plain"});
    constexpr float angles[] = {0.f, 4.f, 10.f, 19.f, 31.f, 46.f, 64.f, 80.f, 90.f, 90.f};
    for (float degrees : angles) {
        auto frame = standing;
        const float radians = degrees * 0.01745329252f;
        const float c = std::cos(radians), s = std::sin(radians);
        float floor = std::numeric_limits<float>::max();
        for (std::size_t offset = 0; offset < frame.vertices.size(); offset += frame.kFloatsPerVertex) {
            float* v = frame.vertices.data() + offset;
            const float y = v[1], z = v[2], ny = v[4], nz = v[5];
            v[1] = y*c - z*s; v[2] = y*s + z*c;
            v[4] = ny*c - nz*s; v[5] = ny*s + nz*c;
            floor = std::min(floor, v[1]);
            if (v[6] > .9f && v[7] < .4f && v[8] < .1f) {
                v[6] = .045f; v[7] = .065f; v[8] = .08f;
            }
        }
        for (std::size_t offset = 1; offset < frame.vertices.size(); offset += frame.kFloatsPerVertex)
            frame.vertices[offset] -= floor;
        model.frames.push_back(std::move(frame));
    }
    return model;
}

} // namespace nachtsignal

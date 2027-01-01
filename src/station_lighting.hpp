#pragma once

#include <fuhgame/runtime/spawn.hpp>

#include <array>
#include <cstddef>
#include <utility>

namespace nachtsignal {

/// Authored point lights, in metres and the Engine's existing light units.
/// Markers identify real positions in the level; no coordinates in C++.
struct StationLight {
    const char* anchor;
    float height;
    std::array<float, 3> color;
    float intensity;
    float radius;
};

inline constexpr std::array<StationLight, 3> entranceLights{{
    {"light-diagnostics", 2.45f, {.18f, .78f, 1.f}, 7.f, 6.f},
    {"light-warning", 2.45f, {1.f, .46f, .12f}, 6.f, 5.f},
    {"light-entry-fill", 2.7f, {.72f, .85f, 1.f}, 4.f, 7.f}
}};

/// Native ECS state is recreated with the level. Lamps are persistent host
/// inputs, not commands; publishing every tick would leak entities.
struct StationLightingInitialized {};

inline void initializeStationLighting(fuhgame::entity::Registry& registry) {
    using namespace fuhgame;
    if (registry.each<StationLightingInitialized>([](entity::Entity, const StationLightingInitialized&) {}))
        return;
    bool entrance = false;
    registry.each<runtime::CurrentLevel>([&](entity::Entity, const runtime::CurrentLevel& level) {
        entrance = level.id == "station";
    });
    if (!entrance) return;
    for (const auto& specification : entranceLights) {
        runtime::Lamp lamp;
        lamp.at = specification.anchor;
        lamp.height = specification.height;
        for (std::size_t channel = 0; channel < specification.color.size(); ++channel)
            lamp.color[channel] = specification.color[channel];
        lamp.intensity = specification.intensity;
        lamp.radius = specification.radius;
        lamp.nightOnly = false;
        lamp.flicker = false;  // deterministic authored lighting
        registry.emplace<runtime::Lamp>(registry.create(), std::move(lamp));
    }
    registry.emplace<StationLightingInitialized>(registry.create(), StationLightingInitialized{});
}

} // namespace nachtsignal

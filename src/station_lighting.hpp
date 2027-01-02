#pragma once

#include <fuhgame/runtime/spawn.hpp>

#include <array>
#include <cstddef>
#include <utility>
#include <string>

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

/// Lower output for the smaller lab, with a neutral key light on the sentry.
inline constexpr std::array<StationLight, 3> labLights{{
    {"lab-key", 2.35f, {.78f, .85f, 1.f}, 4.f, 6.f},
    {"lab-rim", 2.40f, {.18f, .65f, 1.f}, 3.5f, 5.f},
    {"lab-alert", 2.35f, {1.f, .50f, .20f}, 2.7f, 5.f}
}};

inline constexpr std::array<StationLight, 10> missionLights{{
    {"mission-entry-key", 2.45f, {.76f, .88f, 1.f}, 3.8f, 6.f},
    {"mission-entry-alert", 2.35f, {1.f, .45f, .16f}, 2.5f, 5.f},
    {"mission-relay-key", 2.45f, {.27f, .78f, 1.f}, 4.f, 6.f},
    {"mission-relay-fill", 2.5f, {.77f, .87f, 1.f}, 3.f, 5.5f},
    // Route cues use the same persistent Lamp API. Objective rooms
    // have violet, turquoise and green keys; the service hall is amber.
    {"mission-calibration", 2.45f, {.64f, .29f, 1.f}, 5.f, 7.f},
    {"mission-verification", 2.45f, {.10f, .86f, .81f}, 5.f, 6.f},
    {"nav-central", 2.4f, {1.f, .65f, .24f}, 3.f, 6.f},
    {"nav-service", 2.45f, {1.f, .65f, .24f}, 3.5f, 7.f},
    {"nav-lock", 2.45f, {1.f, .65f, .24f}, 3.5f, 7.f},
    {"mission-extract", 2.4f, {.52f, 1.f, .77f}, 6.f, 10.f}
}};

/// Native ECS state is recreated with the level. Lamps are persistent host
/// inputs, not commands; publishing every tick would leak entities.
struct StationLightingInitialized {};

inline void initializeStationLighting(fuhgame::entity::Registry& registry) {
    using namespace fuhgame;
    if (registry.each<StationLightingInitialized>([](entity::Entity, const StationLightingInitialized&) {}))
        return;
    std::string levelId;
    registry.each<runtime::CurrentLevel>([&](entity::Entity, const runtime::CurrentLevel& level) {
        levelId = level.id;
    });
    // Resolve the plan before any structural edits; no registry pointer is
    // retained or accessed after creating entities.
    const StationLight* begin = nullptr;
    std::size_t count = 0;
    const auto select = [&](const auto& plan) { begin = plan.data(); count = plan.size(); };
    if (levelId == "station") select(entranceLights);
    else if (levelId == "sentry-lab") select(labLights);
    else if (levelId == "signal-recovery") select(missionLights);
    else return;
    for (std::size_t index = 0; index < count; ++index) {
        const auto& specification = begin[index];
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

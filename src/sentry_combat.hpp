#pragma once

#include "device_feedback.hpp"
#include "sentry_presence.hpp"

#include <fuhgame/runtime/combat.hpp>
#include <fuhgame/runtime/eye_aim.hpp>

#include <algorithm>
#include <cmath>
#include <limits>
#include <optional>
#include <vector>

namespace nachtsignal {

inline constexpr float pulseRange = 12.f; // fictional game units (metres)
inline constexpr float pulseDamage = 1.f;

/// Game owns this compact per-level state. Health is the last host-confirmed
/// value, not predicted from the number of pulses.
struct SentryCombat {
    unsigned requests = 0;
    float health = sentryHealth;
    bool disabled = false;
};

inline std::optional<fuhgame::runtime::Strike> acceptedStrike(
    DeviceCue cue, const fuhgame::runtime::EyeAimSample& sample) {
    if (cue != DeviceCue::Pulse || !sample.valid || sample.world || sample.target != sentryId ||
        !std::isfinite(sample.distance) || sample.distance < 0.f || sample.distance > pulseRange)
        return std::nullopt;
    fuhgame::runtime::Strike strike;
    strike.id = sample.target;
    strike.damage = pulseDamage;
    return strike;
}

/// Register the opt-in query on its own entity, once in an encounter level. The
/// Player writes a fresh sample before every subsequent native fixed tick.
inline void prepareSentryCombat(fuhgame::entity::Registry& registry) {
    using namespace fuhgame;
    if (registry.each<SentryCombat>([](entity::Entity, const SentryCombat&) {})) return;
    if (!hasSentryEncounter(registry)) return;
    const auto handle = registry.create();
    registry.emplace<SentryCombat>(handle, SentryCombat{});
    registry.emplace<runtime::EyeAim>(handle, runtime::EyeAim{pulseRange, {}});
}

inline SentryCombat displayedSentry(const fuhgame::entity::Registry& registry) {
    SentryCombat result;
    registry.each<SentryCombat>([&](fuhgame::entity::Entity, const SentryCombat& state) { result = state; });
    return result;
}

/// Recreate a stationary encounter using the last host-confirmed health.
inline void requestEncounterSentry(fuhgame::entity::Registry& registry) {
    const auto state = displayedSentry(registry);
    if (!state.disabled) requestStationSentry(registry, state.health);
}

/// Consume only feedback concerning this game's particular actor. Other
/// events belong to their own consumers. No registry mutation in a query.
inline void consumeSentryFeedback(fuhgame::entity::Registry& registry) {
    using namespace fuhgame;
    entity::Entity owner{};
    if (!registry.each<SentryCombat>([&](entity::Entity handle, const SentryCombat&) { owner = handle; })) return;
    std::vector<entity::Entity> consumed;
    bool requestRemoval = false;
    auto* state = registry.get<SentryCombat>(owner);
    registry.each<runtime::Hurt>([&](entity::Entity handle, const runtime::Hurt& event) {
        if (event.id != sentryId) return;
        if (!state->disabled && std::isfinite(event.health))
            state->health = std::clamp(event.health, 0.f, sentryHealth);
        consumed.push_back(handle);
    });
    registry.each<runtime::Defeated>([&](entity::Entity handle, const runtime::Defeated& event) {
        if (event.id != sentryId) return;
        if (!state->disabled) requestRemoval = true;
        state->disabled = true;
        state->health = 0.f;
        consumed.push_back(handle);
    });
    for (const auto handle : consumed) registry.destroy(handle);
    // Defeated stops the actor; explicit removal lets the host play its
    // authored shutdown clip. Only the first confirmation can request it.
    if (requestRemoval) {
        registry.emplace<runtime::DespawnRequest>(registry.create(), runtime::DespawnRequest{sentryId});
        // Only a host-confirmed defeat in the mission unlocks the relay.
        // The Engine owns the mission variable and applies the one-shot
        // delta on its next logic tick; the lab has no such variable.
        if (currentLevelIs(registry, signalRecoveryId))
            registry.emplace<runtime::VariableRequest>(registry.create(),
                runtime::VariableRequest{relayUnlockedVariable, 1.0});
    }
}

/// Dispatch at most one strike per accepted pulse. The Engine owns health,
/// applies the request, and emits feedback for the next native tick.
inline void emitSentryStrike(fuhgame::entity::Registry& registry, DeviceCue cue) {
    using namespace fuhgame;
    std::optional<runtime::Strike> strike;
    registry.each<SentryCombat>([&](entity::Entity handle, SentryCombat& state) {
        if (state.disabled) return;
        if (const auto* aim = registry.get<runtime::EyeAim>(handle)) {
            strike = acceptedStrike(cue, aim->sample);
            if (strike && state.requests < std::numeric_limits<unsigned>::max()) ++state.requests;
        }
    });
    if (strike) registry.emplace<runtime::Strike>(registry.create(), std::move(*strike));
}

} // namespace nachtsignal

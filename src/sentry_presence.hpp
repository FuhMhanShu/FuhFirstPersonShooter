#pragma once

#include <fuhgame/runtime/spawn.hpp>

namespace nachtsignal {

inline constexpr char sentryLabId[] = "sentry-lab";
inline constexpr char signalRecoveryId[] = "signal-recovery";
inline constexpr char relayUnlockedVariable[] = "relay-unlocked";
inline constexpr char sentryId[] = "sentry-01";
inline constexpr char sentryAnchor[] = "sentry-spawn";
inline constexpr float sentryHealth = 3.f;

/// State owns the one-shot request, not the host-managed NPC or its handle.
/// Fresh registry = fresh run. Only explicitly authored encounter levels
/// opt into the same host-owned sentry and its shutdown animation.
struct SentryRequested {};

inline bool currentLevelIs(const fuhgame::entity::Registry& registry, const char* levelId) {
    using namespace fuhgame;
    bool matches = false;
    registry.each<runtime::CurrentLevel>([&](entity::Entity, const runtime::CurrentLevel& level) {
        matches = matches || level.id == levelId;
    });
    return matches;
}

inline bool hasSentryEncounter(const fuhgame::entity::Registry& registry) {
    return currentLevelIs(registry, sentryLabId) || currentLevelIs(registry, signalRecoveryId);
}

inline void requestStationSentry(fuhgame::entity::Registry& registry, float health = sentryHealth) {
    using namespace fuhgame;
    if (registry.each<SentryRequested>([](entity::Entity, const SentryRequested&) {}) ||
        !hasSentryEncounter(registry)) return;
    runtime::SpawnRequest request;
    request.id = sentryId;
    request.asset = "sentry-agent";
    request.at = sentryAnchor;
    request.health = health;
    request.model = "station-sentry";
    request.deathModel = "station-sentry-shutdown";
    request.reportHurt = true;
    registry.emplace<runtime::SpawnRequest>(registry.create(), std::move(request));
    registry.emplace<SentryRequested>(registry.create(), SentryRequested{});
}

} // namespace nachtsignal

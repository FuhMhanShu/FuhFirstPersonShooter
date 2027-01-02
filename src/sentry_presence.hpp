#pragma once

#include <fuhgame/runtime/spawn.hpp>

namespace nachtsignal {

inline constexpr char sentryLabId[] = "sentry-lab";
inline constexpr char sentryId[] = "sentry-01";
inline constexpr char sentryAnchor[] = "sentry-spawn";
inline constexpr float sentryHealth = 3.f;

/// State owns the one-shot request, not the host-managed NPC or its handle.
/// Fresh registry = fresh run. The dedicated lab remains isolated from the
/// mission until the combat and feedback systems are integrated.
struct SentryRequested {};

inline void requestLabSentry(fuhgame::entity::Registry& registry) {
    using namespace fuhgame;
    if (registry.each<SentryRequested>([](entity::Entity, const SentryRequested&) {})) return;
    bool inLab = false;
    registry.each<runtime::CurrentLevel>([&](entity::Entity, const runtime::CurrentLevel& level) {
        inLab = level.id == sentryLabId;
    });
    if (!inLab) return;
    runtime::SpawnRequest request;
    request.id = sentryId;
    request.asset = "sentry-agent";
    request.at = sentryAnchor;
    request.health = sentryHealth;
    request.model = "station-sentry";
    request.deathModel = "station-sentry-shutdown";
    request.reportHurt = true;
    registry.emplace<runtime::SpawnRequest>(registry.create(), std::move(request));
    registry.emplace<SentryRequested>(registry.create(), SentryRequested{});
}

} // namespace nachtsignal

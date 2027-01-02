#include "../src/sentry_combat.hpp"

#include <limits>
#include <iostream>

int main() {
    using namespace fuhgame;
    using namespace nachtsignal;
    runtime::EyeAimSample sample;
    sample.valid = true;
    sample.target = sentryId;
    sample.distance = 4.f;
    auto accepted = acceptedStrike(DeviceCue::Pulse, sample);
    if (!accepted || accepted->id != sentryId || accepted->damage != pulseDamage) return 1;
    if (acceptedStrike(DeviceCue::None, sample) || acceptedStrike(DeviceCue::Empty, sample) ||
        acceptedStrike(DeviceCue::Charge, sample)) return 2;
    sample.world = true;
    if (acceptedStrike(DeviceCue::Pulse, sample)) return 3;
    sample.world = false;
    sample.valid = false;
    if (acceptedStrike(DeviceCue::Pulse, sample)) return 4;
    sample.valid = true;
    sample.distance = pulseRange + 1.f;
    if (acceptedStrike(DeviceCue::Pulse, sample)) return 5;
    sample.distance = std::numeric_limits<float>::quiet_NaN();
    if (acceptedStrike(DeviceCue::Pulse, sample)) return 6;
    sample.distance = 4.f;
    sample.target = "other";
    if (acceptedStrike(DeviceCue::Pulse, sample)) return 7;
    sample.target = sentryId;

    entity::Registry registry;
    prepareSentryCombat(registry);
    if (registry.each<runtime::EyeAim>([](entity::Entity, const runtime::EyeAim&) {})) return 8;
    registry.emplace<runtime::CurrentLevel>(registry.create(), runtime::CurrentLevel{sentryLabId,true,"",""});
    prepareSentryCombat(registry);
    prepareSentryCombat(registry);
    unsigned queries = 0;
    registry.each<runtime::EyeAim>([&](entity::Entity, runtime::EyeAim& aim) {
        ++queries;
        aim.sample = sample;
    });
    if (queries != 1) return 9;
    PulseDevice device;
    emitSentryStrike(registry, requestPulse(device));
    emitSentryStrike(registry, requestPulse(device)); // recovery rejects repeat
    unsigned strikes = 0;
    registry.each<runtime::Strike>([&](entity::Entity, const runtime::Strike&) { ++strikes; });
    if (strikes != 1 || displayedSentry(registry).requests != 1 || displayedSentry(registry).health != sentryHealth) return 10;
    registry.emplace<runtime::Hurt>(registry.create(), runtime::Hurt{sentryId, 2.f});
    registry.emplace<runtime::Hurt>(registry.create(), runtime::Hurt{"other", 1.f});
    consumeSentryFeedback(registry);
    if (displayedSentry(registry).health != 2.f) return 11;
    unsigned remaining = 0;
    registry.each<runtime::Hurt>([&](entity::Entity, const runtime::Hurt& event) {
        if (event.id == "other") ++remaining;
    });
    if (remaining != 1) return 12;
    registry.emplace<runtime::Defeated>(registry.create(), runtime::Defeated{sentryId, {}});
    registry.emplace<runtime::Defeated>(registry.create(), runtime::Defeated{sentryId, {}});
    registry.emplace<runtime::Defeated>(registry.create(), runtime::Defeated{"other", {}});
    consumeSentryFeedback(registry);
    emitSentryStrike(registry, DeviceCue::Pulse);
    if (!displayedSentry(registry).disabled || displayedSentry(registry).health != 0.f ||
        displayedSentry(registry).requests != 1) return 13;
    std::vector<runtime::SpawnRequest> spawns;
    std::vector<runtime::DespawnRequest> despawns;
    std::vector<runtime::VariableRequest> variables;
    runtime::takeSpawnRequests(registry, spawns, despawns, variables);
    if (despawns.size() != 1 || despawns.front().id != sentryId || !variables.empty()) return 14;
    registry.emplace<runtime::Defeated>(registry.create(), runtime::Defeated{sentryId, {}});
    consumeSentryFeedback(registry);
    runtime::takeSpawnRequests(registry, spawns, despawns, variables);
    if (!despawns.empty()) return 15;
    unsigned otherDefeats = 0;
    registry.each<runtime::Defeated>([&](entity::Entity, const runtime::Defeated& event) { if (event.id == "other") ++otherDefeats; });
    if (otherDefeats != 1) return 16;
    // Mission unlock is emitted once, from genuine host feedback only.
    entity::Registry mission;
    mission.emplace<runtime::CurrentLevel>(mission.create(), runtime::CurrentLevel{signalRecoveryId,true,"",""});
    prepareSentryCombat(mission);
    prepareSentryCombat(mission);
    unsigned missionQueries = 0;
    mission.each<runtime::EyeAim>([&](entity::Entity, runtime::EyeAim&) { ++missionQueries; });
    if (missionQueries != 1) return 17;
    mission.emplace<runtime::Hurt>(mission.create(), runtime::Hurt{sentryId, 0.f});
    mission.emplace<runtime::Defeated>(mission.create(), runtime::Defeated{"other", {}});
    consumeSentryFeedback(mission);
    despawns.clear();
    variables.clear();
    runtime::takeSpawnRequests(mission, spawns, despawns, variables);
    if (!despawns.empty() || !variables.empty() || displayedSentry(mission).disabled) return 18;
    mission.emplace<runtime::Defeated>(mission.create(), runtime::Defeated{sentryId, {}});
    mission.emplace<runtime::Defeated>(mission.create(), runtime::Defeated{sentryId, {}});
    consumeSentryFeedback(mission);
    runtime::takeSpawnRequests(mission, spawns, despawns, variables);
    if (despawns.size() != 1 || variables.size() != 1 ||
        variables.front().variable != relayUnlockedVariable || variables.front().add != 1.0) return 19;
    despawns.clear();
    variables.clear();
    mission.emplace<runtime::Defeated>(mission.create(), runtime::Defeated{sentryId, {}});
    consumeSentryFeedback(mission);
    runtime::takeSpawnRequests(mission, spawns, despawns, variables);
    if (!despawns.empty() || !variables.empty()) return 20;
    std::cout << "Sentry combat: accepted pulse, rejected occlusion/cooldown and host-confirmed state passed\n";
    return 0;
}

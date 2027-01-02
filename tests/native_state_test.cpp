#include "../src/native_state.hpp"
#include <iostream>
#include <cstdlib>

using namespace fuhgame;
using namespace nachtsignal;
using fuhglgraphics::io::Json;

#define CHECK(condition) do { if (!(condition)) { std::cerr << __FILE__ << ':' << __LINE__ << ": " #condition << '\n'; return EXIT_FAILURE; } } while (false)

namespace {
void level(entity::Registry& registry, const char* id = signalRecoveryId) {
    registry.emplace<runtime::CurrentLevel>(registry.create(), runtime::CurrentLevel{id,true,"",""});
}
bool rejected(entity::Registry& registry, const Json& value) {
    try { loadNativeState(registry, value); }
    catch (const std::runtime_error&) { return true; }
    return false;
}
}

int main() {
    entity::Registry original;
    level(original);
    PulseDevice device;
    device.pulse();
    device.advance(PulseDevice::recoveryTicks);
    device.beginCharge();
    device.advance(17);
    createDevice(original, device);
    prepareSentryCombat(original);
    requestEncounterSentry(original);
    Json saved;
    std::string reason;
    // Do not publish a save until the host has booked the spawn and feedback.
    CHECK(!saveNativeState(original, false, saved, reason) && reason.empty() && saved.isNull());
    std::vector<runtime::SpawnRequest> spawns;
    std::vector<runtime::DespawnRequest> despawns;
    std::vector<runtime::VariableRequest> variables;
    runtime::takeSpawnRequests(original, spawns, despawns, variables);
    CHECK(spawns.size() == 1 && spawns.front().health == sentryHealth);
    original.emplace<runtime::Hurt>(original.create(), runtime::Hurt{sentryId, 2.f});
    CHECK(!saveNativeState(original, false, saved, reason) && saved.isNull());
    consumeSentryFeedback(original);
    original.each<SentryCombat>([](entity::Entity, SentryCombat& state) { state.requests = 1; });
    CHECK(saveNativeState(original, false, saved, reason));
    // Exercise the real pinned JSON codec, not merely an in-memory copy.
    Json decoded;
    CHECK(fuhglgraphics::io::parseJson(fuhglgraphics::io::writeJson(saved), decoded));
    entity::Registry restored;
    level(restored);
    loadNativeState(restored, decoded);
    CHECK(shownDevice(restored).energy() == 5 && shownDevice(restored).emitted() == 1);
    CHECK(shownDevice(restored).chargeRemaining() == PulseDevice::chargeTicks - 17);
    CHECK(displayedSentry(restored).health == 2.f && displayedSentry(restored).requests == 1);
    int devices = 0, aims = 0, commands = 0;
    restored.each<PulseDevice>([&](entity::Entity, const PulseDevice&) { ++devices; });
    restored.each<runtime::EyeAim>([&](entity::Entity, const runtime::EyeAim&) { ++aims; });
    restored.each<runtime::PointerCommands>([&](entity::Entity, const runtime::PointerCommands&) { ++commands; });
    CHECK(devices == 1 && aims == 1 && commands == 1);
    prepareSentryCombat(restored);
    requestEncounterSentry(restored);
    requestEncounterSentry(restored);
    spawns.clear();
    runtime::takeSpawnRequests(restored, spawns, despawns, variables);
    CHECK(spawns.size() == 1 && spawns.front().health == 2.f && spawns.front().id == sentryId);

    // Defeat creates a relay delta once; wait for its host consumption. A
    // restored defeat must not respawn or replay that delta.
    restored.emplace<runtime::Defeated>(restored.create(), runtime::Defeated{sentryId, {}});
    consumeSentryFeedback(restored);
    CHECK(!saveNativeState(restored, false, saved, reason));
    CHECK(saved.at("sentry").at("health").number == 2.0);
    spawns.clear();
    runtime::takeSpawnRequests(restored, spawns, despawns, variables);
    CHECK(despawns.size() == 1 && variables.size() == 1 && variables.front().variable == relayUnlockedVariable);
    CHECK(saveNativeState(restored, false, saved, reason));
    entity::Registry defeated;
    level(defeated);
    loadNativeState(defeated, saved);
    prepareSentryCombat(defeated);
    requestEncounterSentry(defeated);
    despawns.clear(); variables.clear();
    runtime::takeSpawnRequests(defeated, spawns, despawns, variables);
    CHECK(spawns.empty() && despawns.empty() && variables.empty());
    CHECK(displayedSentry(defeated).disabled && displayedSentry(defeated).health == 0.f);

    // A different test level must not inherit the mission guard's defeat.
    entity::Registry other;
    level(other, sentryLabId);
    loadNativeState(other, saved);
    prepareSentryCombat(other);
    requestEncounterSentry(other);
    runtime::takeSpawnRequests(other, spawns, despawns, variables);
    CHECK(spawns.size() == 1 && spawns.front().health == sentryHealth);
    CHECK(shownDevice(other).energy() == 5);

    // Reject malformed JSON before publishing any component.
    auto invalid = saved;
    invalid.obj["device"].obj["charge"].number = 0.5;
    entity::Registry bad;
    level(bad);
    CHECK(rejected(bad, invalid));
    CHECK(!bad.each<PulseDevice>([](entity::Entity, const PulseDevice&) {}));
    invalid = saved;
    invalid.obj["sentry"].obj["health"].number = 2;
    CHECK(rejected(bad, invalid));
    CHECK(!bad.each<PulseDevice>([](entity::Entity, const PulseDevice&) {}));
    invalid = saved;
    invalid.obj["version"].number = 2;
    CHECK(rejected(bad, invalid));
    CHECK(!bad.each<SentryCombat>([](entity::Entity, const SentryCombat&) {}));
    std::cout << "Native state: round trip, pending feedback, restored guard, defeat and validation passed\n";
    return EXIT_SUCCESS;
}

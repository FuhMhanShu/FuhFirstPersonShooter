#include <fuhgame/project/manifest.hpp>
#include <fuhgame/project/level.hpp>
#include <fuhgame/runtime/game_logic.hpp>

#include <filesystem>
#include <iostream>

/// Test the actual level rules through the shared Engine, not a second
/// implementation of the mission. Player and Editor use the same GameLogic.
int main(int argc, char** argv) {
    using namespace fuhgame;
    if (argc != 2) return 1;
    const std::filesystem::path root(argv[1]);
    std::string error;
    project::Manifest manifest;
    project::LevelDocument level;
    if (!project::loadManifest(root, manifest, error) ||
        !project::loadLevel(root, "levels/signal-recovery.json", manifest, level, error)) {
        std::cerr << error << '\n';
        return 1;
    }
    runtime::GameLogic logic;
    logic.build(level.logic);
    runtime::LogicRequests requests;
    std::uint64_t tick = 0;
    const auto enter = [&](const char* zone) {
        runtime::LogicInput input;
        input.zones.push_back({zone, true, false});
        input.inside.push_back(zone);
        logic.step(++tick, 1.0 / 60.0, input, requests);
    };
    const auto stage = [&] { return logic.value("mission-stage").value_or(-1); };
    int failures = 0;
    const auto check = [&](bool ok, const char* text) {
        if (!ok) { std::cerr << "FAILED: " << text << '\n'; ++failures; }
    };
    logic.tick(++tick, 1.0 / 60.0, {}, requests);
    check(stage() == 0 && !logic.timerRunning("relay-time"), "briefing before clock");
    enter("extract-zone");
    enter("signal-zone");
    check(stage() == 0 && logic.outcome() == runtime::GameOutcome::Playing, "no skipping");
    enter("power-zone");
    check(stage() == 1 && logic.timerRunning("relay-time"), "power starts clock");
    const double beforeRetry = logic.timerRemaining("relay-time");
    enter("power-zone");
    check(stage() == 1 && logic.timerRemaining("relay-time") < beforeRetry, "duplicate cannot restart timer");
    enter("extract-zone");
    check(stage() == 1 && logic.outcome() == runtime::GameOutcome::Playing, "no early extraction");
    enter("signal-zone");
    check(stage() == 1 && logic.value("relay-unlocked") == 0.0, "active sentry blocks signal");
    enter("extract-zone");
    check(stage() == 1 && logic.outcome() == runtime::GameOutcome::Playing, "locked signal blocks extraction");
    enter("signal-zone");
    check(logic.addLater("relay-unlocked", 1.0), "host delta targets the authored variable");
    runtime::LogicInput staying;
    staying.inside.push_back("signal-zone");
    logic.step(++tick, 1.0 / 60.0, staying, requests);
    check(stage() == 2, "signal captured while staying in zone after confirmed defeat");
    enter("signal-zone");
    enter("extract-zone");
    check(stage() == 3 && logic.outcome() == runtime::GameOutcome::Won &&
          !logic.timerRunning("relay-time"), "mission won");
    check(logic.outcomeText() == "mission.win" && !logic.overflowed(), "win message and rule budget");

    logic.build(level.logic); // fresh level, independent of the prior run
    tick = 0;
    check(logic.value("relay-unlocked") == 0.0 && stage() == 0, "fresh mission resets clearance");
    enter("power-zone");
    for (int i = 0; i < 121; ++i) logic.tick(++tick, 1.0, {}, requests);
    check(logic.outcome() == runtime::GameOutcome::Lost &&
          logic.outcomeText() == "mission.loss", "timer expiry");
    enter("signal-zone");
    enter("extract-zone");
    check(logic.outcome() == runtime::GameOutcome::Lost && stage() == 1, "loss cannot be reversed");
    // Real authored alarm-field rules. Enter, survive the telegraph, take
    // one pulse, retreat, and disable the source; no duplicate health model.
    logic.build(level.logic);
    tick = 0;
    const auto integrity = [&] { return logic.value("suit-integrity").value_or(-1); };
    const auto stay = [&](double seconds) {
        runtime::LogicInput input;
        input.inside.push_back("signal-zone");
        logic.step(++tick, seconds, input, requests);
    };
    const auto retreat = [&] {
        runtime::LogicInput input;
        input.zones.push_back({"signal-zone", false, false});
        logic.step(++tick, 1.0 / 60.0, input, requests);
    };
    enter("power-zone");
    enter("signal-zone");
    stay(1.0);
    check(integrity() == 4 && logic.timerRunning("sentry-field"), "alarm telegraph before first pulse");
    enter("signal-zone"); // duplicate must not postpone the pulse
    stay(1.1);
    check(integrity() == 3, "one pulse drains one suit point");
    retreat();
    check(!logic.timerRunning("sentry-field"), "retreat stops field");
    for (int i = 0; i < 6; ++i) logic.tick(++tick, 1.0, {}, requests);
    check(integrity() == 3, "outside the field no damage");
    enter("signal-zone");
    stay(.5);
    check(integrity() == 3, "re-entry has a fresh warning interval");
    check(logic.addLater("relay-unlocked", 1.0), "confirmed defeat unlocks field");
    stay(1.0 / 60.0);
    for (int i = 0; i < 6; ++i) stay(1.0);
    check(integrity() == 3 && stage() == 2 && !logic.timerRunning("sentry-field"), "disabled sentry cannot damage");
    retreat();
    enter("extract-zone");
    check(logic.outcome() == runtime::GameOutcome::Won, "survivable encounter");

    logic.build(level.logic);
    tick = 0;
    check(integrity() == 4 && !logic.timerRunning("sentry-field"), "fresh suit and field state");
    enter("power-zone");
    enter("signal-zone");
    for (int i = 0; i < 10; ++i) stay(1.0);
    check(integrity() == 0 && logic.outcome() == runtime::GameOutcome::Lost &&
          logic.outcomeText() == "mission.suitLoss", "suit depletion loses rather than timer expiry");
    check(!logic.timerRunning("relay-time") && !logic.timerRunning("sentry-field"), "loss stops both clocks");
    check(!logic.overflowed(), "alarm rules remain within budget");
    if (failures == 0) std::cout << "Signal recovery mission tests passed\n";
    return failures ? 1 : 0;
}

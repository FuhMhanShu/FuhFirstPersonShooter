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
    if (failures == 0) std::cout << "Signal recovery mission tests passed\n";
    return failures ? 1 : 0;
}

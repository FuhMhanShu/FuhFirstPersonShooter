#include <fuhgame/project/manifest.hpp>
#include <fuhgame/project/level.hpp>
#include <fuhgame/project/level_world.hpp>
#include <fuhgame/runtime/game_logic.hpp>

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <map>
#include <set>
#include <vector>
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
    // The real Player uses this same world generation API. Record the graph
    // and ensure mission placements remain in connected, distinct rooms when
    // the pinned upstream dungeon generator or authored coordinates change.
    project::LevelDungeonContent dungeon;
    if (!level.world || !project::generateLevelDungeon(*level.world, dungeon, error)) {
        std::cerr << "Cannot build the mission dungeon: " << error << '\n';
        return 1;
    }
    const auto& layout = dungeon.level;
    std::cout << "Mission topology " << layout.topologyHash << " entrance " << layout.entrance
              << " exit " << layout.exit << '\n';
    std::map<unsigned, std::vector<unsigned>> adjacency;
    for (const auto& room : layout.rooms) {
        adjacency[room.id];
        std::cout << "Room " << room.id << " centre " << room.center.x << ',' << room.center.z
                  << " half " << room.halfInterior.x << ',' << room.halfInterior.z
                  << " depth " << room.depth << '\n';
    }
    for (const auto& portal : layout.portals) {
        check(adjacency.count(portal.roomA) && adjacency.count(portal.roomB), "portal connects existing rooms");
        adjacency[portal.roomA].push_back(portal.roomB);
        adjacency[portal.roomB].push_back(portal.roomA);
        std::cout << "Portal " << portal.id << ' ' << portal.roomA << '-' << portal.roomB
                  << " centre " << portal.position.x << ',' << portal.position.z << '\n';
    }
    std::set<unsigned> reached{layout.entrance};
    std::vector<unsigned> pending{layout.entrance};
    for (std::size_t i = 0; i < pending.size(); ++i)
        for (const auto neighbour : adjacency[pending[i]])
            if (reached.insert(neighbour).second) pending.push_back(neighbour);
    check(layout.rooms.size() == 9 && reached.size() == layout.rooms.size() &&
          reached.count(layout.exit), "all nine rooms connected to the entrance");
    check(layout.topologyHash == 18349514268705425363ULL, "pinned mission topology is unchanged");
    std::map<std::string, unsigned> missionRooms;
    for (const std::string id : {"power-zone", "signal-zone", "sentry-spawn", "calibration-zone",
                                "verification-zone", "nav-central", "nav-service", "nav-lock", "extract-zone",
                                "restart-preview-anchor"}) {
        const auto placement = std::find_if(level.authored.begin(), level.authored.end(),
            [&](const auto& item) { return item.id == id; });
        if (placement == level.authored.end()) { check(false, "mission placement missing"); continue; }
        const auto& position = placement->transform.translation;
        const auto room = std::find_if(layout.rooms.begin(), layout.rooms.end(), [&](const auto& item) {
            return std::abs(position[0] - item.center.x) <= item.halfInterior.x &&
                   std::abs(position[2] - item.center.z) <= item.halfInterior.z;
        });
        if (room == layout.rooms.end()) { check(false, "mission placement outside room interior"); continue; }
        missionRooms.emplace(id, room->id);
        check(reached.count(room->id), "mission placement is in a connected room");
        std::cout << "Mission placement " << id << " room " << room->id << '\n';
    }
    if (missionRooms.size() == 10) {
        check(missionRooms.at("restart-preview-anchor") == layout.entrance,
              "fresh-run screenshot waypoint remains inside the entrance room");
        const std::vector<std::pair<std::string, unsigned>> route{
            {"power-zone", 0}, {"signal-zone", 1}, {"calibration-zone", 5},
            {"verification-zone", 6}, {"nav-central", 3}, {"nav-service", 4},
            {"nav-lock", 7}, {"extract-zone", 8}};
        check(missionRooms.at("sentry-spawn") == missionRooms.at("signal-zone"), "guard in relay room");
        for (std::size_t i = 0; i < route.size(); ++i) {
            check(missionRooms.at(route[i].first) == route[i].second, "authored route stays in intended room");
            if (i == 0) continue;
            const auto& neighbours = adjacency[route[i-1].second];
            check(std::find(neighbours.begin(), neighbours.end(), route[i].second) != neighbours.end(),
                  "consecutive mission waypoints share a real portal");
        }
    }

    logic.tick(++tick, 1.0 / 60.0, {}, requests);
    check(stage() == 0 && !logic.timerRunning("relay-time"), "briefing before clock");
    enter("extract-zone");
    enter("calibration-zone");
    enter("verification-zone");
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
    enter("verification-zone");
    enter("extract-zone");
    check(stage() == 2 && logic.outcome() == runtime::GameOutcome::Playing, "no skipping calibration");
    enter("calibration-zone");
    check(stage() == 3, "calibration first");
    enter("calibration-zone");
    enter("extract-zone");
    check(stage() == 3 && logic.outcome() == runtime::GameOutcome::Playing, "no skipping verification");
    enter("verification-zone");
    check(stage() == 4, "verification second");
    enter("verification-zone");
    enter("extract-zone");
    check(stage() == 5 && logic.outcome() == runtime::GameOutcome::Won &&
          !logic.timerRunning("relay-time"), "mission won");
    check(logic.outcomeText() == "mission.win" && !logic.overflowed(), "win message and rule budget");

    logic.build(level.logic); // fresh level, independent of the prior run
    tick = 0;
    check(logic.value("relay-unlocked") == 0.0 && stage() == 0 &&
          logic.value("suit-integrity") == 4.0 && logic.outcome() == runtime::GameOutcome::Playing &&
          !logic.timerRunning("relay-time") && !logic.timerRunning("sentry-field"),
          "fresh mission after victory resets clearance, suit, outcome and clocks");
    enter("power-zone");
    for (int i = 0; i < 241; ++i) logic.tick(++tick, 1.0, {}, requests);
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
    enter("calibration-zone");
    enter("verification-zone");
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
    logic.build(level.logic);
    tick = 0;
    logic.tick(++tick, 1.0 / 60.0, {}, requests);
    check(stage() == 0 && integrity() == 4 && logic.value("relay-unlocked") == 0.0 &&
          logic.outcome() == runtime::GameOutcome::Playing && !logic.timerRunning("relay-time") &&
          !logic.timerRunning("sentry-field"), "fresh mission after suit loss");
    if (failures == 0) std::cout << "Signal recovery mission tests passed\n";
    return failures ? 1 : 0;
}

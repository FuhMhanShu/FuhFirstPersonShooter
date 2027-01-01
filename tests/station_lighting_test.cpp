#include "../src/station_lighting.hpp"

#include <cmath>
#include <iostream>
#include <set>
#include <string>

/// Real ECS registration, with independent registries for each level.
template<class Plan>
bool checkPlan(const char* level, const Plan& specifications) {
    using namespace fuhgame;
    using namespace nachtsignal;
    entity::Registry registry;
    initializeStationLighting(registry);
    if (registry.each<runtime::Lamp>([](entity::Entity,const runtime::Lamp&) {})) return false;
    registry.emplace<runtime::CurrentLevel>(registry.create(),runtime::CurrentLevel{level,true,"",""});
    initializeStationLighting(registry);
    initializeStationLighting(registry);
    std::set<std::string> seen;
    bool correct = true;
    registry.each<runtime::Lamp>([&](entity::Entity,const runtime::Lamp& lamp) {
        correct = correct && seen.insert(lamp.at).second && !lamp.nightOnly && !lamp.flicker;
        bool matched = false;
        for (const auto& specification : specifications) {
            if (lamp.at != specification.anchor) continue;
            matched = true;
            correct = correct && lamp.height > 0.f && lamp.height < 3.f &&
                lamp.radius > 0.f && lamp.intensity > 0.f &&
                lamp.height == specification.height && lamp.radius == specification.radius &&
                lamp.intensity == specification.intensity;
            for (std::size_t channel=0;channel<specification.color.size();++channel)
                correct = correct && std::isfinite(lamp.color[channel]) &&
                    lamp.color[channel]>=0.f && lamp.color[channel]<=1.f &&
                    lamp.color[channel]==specification.color[channel];
        }
        correct = correct && matched;
    });
    return correct && seen.size()==specifications.size();
}

int main() {
    using namespace nachtsignal;
    if (!checkPlan("station", entranceLights) ||
        !checkPlan("sentry-lab", labLights) ||
        !checkPlan("signal-recovery", missionLights) ||
        !checkPlan("other", std::array<StationLight,0>{})) return 1;
    std::cout << "Three level-specific light plans; no duplicate or cross-level lights\n";
    return 0;
}

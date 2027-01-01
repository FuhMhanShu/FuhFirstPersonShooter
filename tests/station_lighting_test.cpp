#include "../src/station_lighting.hpp"

#include <cmath>
#include <iostream>
#include <set>
#include <string>

int main() {
    using namespace fuhgame;
    using namespace nachtsignal;
    entity::Registry registry;
    auto lampCount = [&]() {
        std::size_t count = 0;
        registry.each<runtime::Lamp>([&](entity::Entity, const runtime::Lamp&) { ++count; });
        return count;
    };
    initializeStationLighting(registry);
    if (lampCount() != 0) return 1;
    auto current = registry.create();
    registry.emplace<runtime::CurrentLevel>(current, runtime::CurrentLevel{"station", true, "", ""});
    initializeStationLighting(registry);
    initializeStationLighting(registry);
    if (lampCount() != entranceLights.size()) return 2;
    std::set<std::string> seen;
    bool correct = true;
    registry.each<runtime::Lamp>([&](entity::Entity, const runtime::Lamp& lamp) {
        correct = correct && seen.insert(lamp.at).second && !lamp.nightOnly && !lamp.flicker;
        bool matched = false;
        for (const auto& specification : entranceLights) {
            if (lamp.at != specification.anchor) continue;
            matched = true;
            correct = correct && lamp.height > 0.f && lamp.height < 3.f &&
                lamp.radius > 0.f && lamp.intensity > 0.f &&
                lamp.height == specification.height && lamp.radius == specification.radius &&
                lamp.intensity == specification.intensity;
            for (std::size_t channel = 0; channel < specification.color.size(); ++channel)
                correct = correct && std::isfinite(lamp.color[channel]) &&
                    lamp.color[channel] >= 0.f && lamp.color[channel] <= 1.f &&
                    lamp.color[channel] == specification.color[channel];
        }
        correct = correct && matched;
    });
    if (!correct) return 3;
    entity::Registry other;
    other.emplace<runtime::CurrentLevel>(other.create(), runtime::CurrentLevel{"other", true, "", ""});
    initializeStationLighting(other);
    if (other.each<runtime::Lamp>([](entity::Entity, const runtime::Lamp&) {})) return 4;
    std::cout << "Three deterministic station lights; no duplicate or cross-level lights\n";
    return 0;
}

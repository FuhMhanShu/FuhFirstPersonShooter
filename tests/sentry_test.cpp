#include "../src/sentry_model.hpp"
#include "../src/sentry_presence.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>

int main() {
    using namespace nachtsignal;
    using namespace fuhgame;
    // The enemy must fit the authored NPC envelope (within the 1.16 m
    // horizontal diameter and 1.82 m height) and stand on the ground.
    const auto model = stationSentry(), repeated = stationSentry();
    if (model.name != "station-sentry" || model.frames.size() != 1 || repeated.frames.size() != 1) return 1;
    const auto& mesh = model.frames.front();
    if (mesh.vertices != repeated.frames.front().vertices || mesh.indices != repeated.frames.front().indices ||
        mesh.indices.empty() || mesh.indices.size() % 3 || mesh.vertexCount() > 3000 ||
        mesh.vertices.size() % mesh.kFloatsPerVertex) return 2;
    for (const auto i : mesh.indices) if (i >= mesh.vertexCount()) return 3;
    for (const auto component : mesh.vertices) if (!std::isfinite(component)) return 4;
    float minY = 100.f, maxY = -100.f;
    for (std::size_t i = 0; i < mesh.vertices.size(); i += mesh.kFloatsPerVertex) {
        const float x = mesh.vertices[i], y = mesh.vertices[i+1], z = mesh.vertices[i+2];
        if (std::abs(x) > .58f || std::abs(z) > .58f) return 5;
        minY = std::min(minY, y);
        maxY = std::max(maxY, y);
    }
    if (std::abs(minY) > .001f || maxY < 1.80f || maxY > 1.821f) return 6;

    // Shutdown uses identical topology, finite normals, no lit orange sensor
    // and ends on the floor, no taller than the original body's depth.
    const auto shutdown = stationSentryShutdown();
    if (shutdown.name != "station-sentry-shutdown" || shutdown.frames.size() != 10) return 11;
    for (const auto& rule : shutdown.materials) if (rule.material == "glow") return 12;
    float finalHeight = 0.f;
    for (const auto& frame : shutdown.frames) {
        if (frame.indices != mesh.indices || frame.vertexCount() != mesh.vertexCount()) return 13;
        float low = 100.f;
        finalHeight = 0.f;
        for (std::size_t i = 0; i < frame.vertices.size(); i += mesh.kFloatsPerVertex) {
            const float* v = frame.vertices.data() + i;
            for (std::size_t k = 0; k < mesh.kFloatsPerVertex; ++k)
                if (!std::isfinite(v[k])) return 14;
            low = std::min(low, v[1]);
            finalHeight = std::max(finalHeight, v[1]);
            const float lengthSquared = v[3]*v[3] + v[4]*v[4] + v[5]*v[5];
            if (std::abs(lengthSquared - 1.f) > .01f || (v[6] > .9f && v[7] < .4f && v[8] < .1f)) return 15;
        }
        if (std::abs(low) > .001f) return 16;
    }
    if (finalHeight > .7f) return 17;

    // Real ECS request is consumed once and is not recreated next tick.
    entity::Registry registry;
    requestStationSentry(registry);
    if (registry.each<runtime::SpawnRequest>([](entity::Entity, const runtime::SpawnRequest&) {})) return 7;
    registry.emplace<runtime::CurrentLevel>(registry.create(), runtime::CurrentLevel{sentryLabId,true,"",""});
    requestStationSentry(registry);
    requestStationSentry(registry);
    std::vector<runtime::SpawnRequest> requests;
    std::vector<runtime::DespawnRequest> despawns;
    std::vector<runtime::VariableRequest> variables;
    runtime::takeSpawnRequests(registry, requests, despawns, variables);
    if (requests.size() != 1 || requests.front().id != sentryId || requests.front().at != sentryAnchor ||
        requests.front().asset != "sentry-agent" || requests.front().model != model.name ||
        requests.front().deathModel != shutdown.name ||
        requests.front().health != sentryHealth || !requests.front().reportHurt) return 8;
    requestStationSentry(registry);
    if (registry.each<runtime::SpawnRequest>([](entity::Entity, const runtime::SpawnRequest&) {})) return 9;
    entity::Registry mission;
    mission.emplace<runtime::CurrentLevel>(mission.create(), runtime::CurrentLevel{signalRecoveryId,true,"",""});
    requestStationSentry(mission);
    requestStationSentry(mission);
    requests.clear();
    runtime::takeSpawnRequests(mission, requests, despawns, variables);
    if (requests.size() != 1 || requests.front().at != sentryAnchor ||
        requests.front().id != sentryId || requests.front().health != sentryHealth) return 10;
    entity::Registry station;
    station.emplace<runtime::CurrentLevel>(station.create(), runtime::CurrentLevel{"station",true,"",""});
    requestStationSentry(station);
    if (station.each<runtime::SpawnRequest>([](entity::Entity, const runtime::SpawnRequest&) {})) return 18;
    std::cout << mesh.vertexCount() << " sentry vertices; deterministic mesh and one-shot spawn passed\n";
    return 0;
}

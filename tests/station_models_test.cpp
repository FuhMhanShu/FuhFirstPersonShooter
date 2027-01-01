#include "../src/station_models.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>

int main() {
    const auto model = nachtsignal::stationTerminal();
    const auto repeated = nachtsignal::stationTerminal();
    if (model.name != "station-terminal" || model.frames.size() != 1 || repeated.frames.size() != 1) return 1;
    const auto& mesh = model.frames.front();
    const auto& second = repeated.frames.front();
    if (mesh.vertices != second.vertices || mesh.indices != second.indices) return 2;
    if (mesh.vertexCount() == 0 || mesh.vertexCount() > 75000 || mesh.indices.empty() ||
        mesh.indices.size() % 3 != 0 || mesh.vertices.size() % mesh.kFloatsPerVertex != 0) return 3;
    for (const auto index : mesh.indices) if (index >= mesh.vertexCount()) return 4;
    for (const float value : mesh.vertices) if (!std::isfinite(value)) return 5;
    float minY = 100.f, maxY = -100.f;
    float minX = 100.f, maxX = -100.f;
    for (std::size_t i = 0; i < mesh.vertices.size(); i += mesh.kFloatsPerVertex) {
        minX = std::min(minX, mesh.vertices[i]);
        maxX = std::max(maxX, mesh.vertices[i]);
        minY = std::min(minY, mesh.vertices[i + 1]);
        maxY = std::max(maxY, mesh.vertices[i + 1]);
    }
    if (std::abs(minY) > .001f || maxY < 1.4f || maxY > 1.5f ||
        minX < -.5f || maxX > .5f) return 6;
    std::cout << "Station terminal: " << mesh.vertexCount() << " vertices, "
              << mesh.indices.size() / 3 << " triangles; bounds and determinism passed\n";
    return 0;
}

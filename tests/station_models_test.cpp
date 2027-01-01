#include "../src/station_models.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>

/// Verify original models are deterministic, use only valid finite geometry,
/// stand on y=0 and stay within the authored placement and triangle budgets.
int main() {
    using namespace nachtsignal;
    const auto validate = [](const fuhgame::project::ModelMesh& model,
                             const fuhgame::project::ModelMesh& repeated,
                             const char* name, float width, float height, std::size_t vertexBudget) {
        if (model.name != name || model.frames.size() != 1 || repeated.frames.size() != 1) return false;
        const auto& mesh = model.frames.front();
        const auto& second = repeated.frames.front();
        if (mesh.vertices != second.vertices || mesh.indices != second.indices) return false;
        if (mesh.vertexCount() == 0 || mesh.vertexCount() > vertexBudget || mesh.indices.empty() ||
            mesh.indices.size() % 3 != 0 || mesh.vertices.size() % mesh.kFloatsPerVertex != 0) return false;
        for (const auto index : mesh.indices) if (index >= mesh.vertexCount()) return false;
        for (const float value : mesh.vertices) if (!std::isfinite(value)) return false;
        float minY = 100.f, maxY = -100.f, minX = 100.f, maxX = -100.f;
        for (std::size_t i = 0; i < mesh.vertices.size(); i += mesh.kFloatsPerVertex) {
            minX = std::min(minX, mesh.vertices[i]);
            maxX = std::max(maxX, mesh.vertices[i]);
            minY = std::min(minY, mesh.vertices[i + 1]);
            maxY = std::max(maxY, mesh.vertices[i + 1]);
        }
        if (std::abs(minY) > .001f || std::abs(maxY - height) > .06f ||
            std::abs(maxX - minX - width) > .06f) return false;
        std::cout << name << ": " << mesh.vertexCount() << " vertices, "
                  << mesh.indices.size() / 3 << " triangles; bounds and determinism passed\n";
        return true;
    };
    return validate(stationTerminal(), stationTerminal(), "station-terminal", .92f, 1.44f, 75000) &&
           validate(stationBulkhead(), stationBulkhead(), "station-bulkhead", 1.86f, 3.f, 2500) &&
           validate(stationPortalHeader(), stationPortalHeader(), "station-portal-header", 2.24f, .36f, 1500) ? 0 : 1;
}

#pragma once

#include <fuhgame/project/model_mesh.hpp>
#include <fuhgl/render/solid.hpp>

#include <utility>
#include <vector>

namespace nachtsignal {
namespace detail {
using fuhgl::math::Vec3;
using fuhgl::render::MeshData;

/// Concatenate existing engine mesh data without changing vertex attributes.
/// Convert non-indexed parts to indexed triangles, as the destination is indexed.
inline void appendPart(MeshData& destination, MeshData part, Vec3 offset = {}) {
    const auto base = static_cast<unsigned int>(destination.vertexCount());
    for (std::size_t i = 0; i < part.vertices.size(); i += MeshData::kFloatsPerVertex) {
        part.vertices[i] += offset.x;
        part.vertices[i + 1] += offset.y;
        part.vertices[i + 2] += offset.z;
    }
    destination.vertices.insert(destination.vertices.end(), part.vertices.begin(), part.vertices.end());
    if (part.indices.empty()) {
        for (std::size_t i = 0; i < part.vertexCount(); ++i)
            destination.indices.push_back(base + static_cast<unsigned int>(i));
    } else {
        for (const auto index : part.indices) destination.indices.push_back(base + index);
    }
}
} // namespace detail

/// Original station terminal: graphite chassis, brushed-metal rails, recessed
/// cyan diagnostics and amber warning strip. Built once by the module model
/// catalogue, on the CPU, using the existing box and CSG APIs. Faces -Z.
inline fuhgame::project::ModelMesh stationTerminal() {
    using namespace fuhgl::render;
    using detail::Vec3;
    MeshData mesh;
    const Vec3 graphite{.10f, .15f, .19f}, steel{.40f, .49f, .53f};
    const Vec3 deepTeal{.035f, .18f, .21f}, cyan{.10f, .85f, .91f};
    const Vec3 amber{.94f, .50f, .13f};
    const auto box = [&](Vec3 half, Vec3 center, Vec3 color) {
        detail::appendPart(mesh, shapes::boxData(half, color), center);
    };
    box({.39f, .055f, .30f}, {0.f, .055f, 0.f}, steel);
    box({.23f, .53f, .17f}, {0.f, .64f, 0.f}, graphite);
    box({.29f, .12f, .20f}, {0.f, .23f, 0.f}, deepTeal);
    for (const float side : {-1.f, 1.f}) {
        box({.035f, .48f, .19f}, {side * .26f, .60f, 0.f}, steel);
        box({.018f, .35f, .015f}, {side * .185f, .63f, -.184f}, cyan);
    }
    // A real recess in the housing, not a coplanar decorative rectangle.
    const auto housing = makeCube({.46f, .235f, .25f})
        - translated(makeCube({.36f, .15f, .16f}), {0.f, .025f, -.24f});
    detail::appendPart(mesh, housing->buildMeshData(24, graphite), {0.f, 1.20f, 0.f});
    box({.345f, .135f, .012f}, {0.f, 1.225f, -.14f}, deepTeal);
    // Diagnostic graphic in three columns, visible as physical panel inserts.
    for (int column = 0; column < 3; ++column) {
        const float x = -.21f + .21f * static_cast<float>(column);
        box({.072f, .012f, .012f}, {x, 1.30f, -.158f}, cyan);
        for (int row = 0; row <= column; ++row)
            box({.012f, .032f + .012f * static_cast<float>(row), .012f},
                {x - .04f + .04f * static_cast<float>(row), 1.20f, -.158f}, cyan);
    }
    box({.29f, .022f, .017f}, {0.f, 1.04f, -.253f}, amber);
    for (const float side : {-1.f, 1.f}) {
        box({.035f, .19f, .018f}, {side * .43f, 1.20f, -.25f}, steel);
        box({.02f, .02f, .018f}, {side * .43f, 1.34f, -.27f}, amber);
    }
    fuhgame::project::ModelMesh model;
    model.name = "station-terminal";
    model.frames.push_back(std::move(mesh));
    model.materials = {{{graphite.x, graphite.y, graphite.z}, "iron"},
                       {{steel.x, steel.y, steel.z}, "iron"},
                       {{cyan.x, cyan.y, cyan.z}, "glow"},
                       {{amber.x, amber.y, amber.z}, "glow"}};
    return model;
}
} // namespace nachtsignal

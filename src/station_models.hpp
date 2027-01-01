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

/// Reusable wall cladding: layered graphite panels, metal ribs, original
/// segmented cyan indicator and amber service strip. Faces -Z, dimensions
/// 1.86 x 3.0 x 0.30 m; stays beside the doorway, never spans the portal.
inline fuhgame::project::ModelMesh stationBulkhead() {
    using namespace fuhgl::render;
    using detail::Vec3;
    MeshData mesh;
    const Vec3 shell{.075f, .105f, .135f}, inset{.13f, .20f, .24f};
    const Vec3 steel{.34f, .42f, .47f}, midnight{.035f, .065f, .085f};
    const Vec3 cyan{.09f, .85f, .92f}, amber{.94f, .48f, .10f};
    const auto box = [&](Vec3 half, Vec3 center, Vec3 color) {
        detail::appendPart(mesh, shapes::boxData(half, color), center);
    };
    box({.93f, 1.5f, .10f}, {0.f, 1.5f, 0.f}, shell);
    box({.76f, .93f, .025f}, {0.f, 1.64f, -.112f}, inset);
    box({.76f, .20f, .03f}, {0.f, .28f, -.115f}, midnight);
    for (const float side : {-1.f, 1.f}) {
        box({.065f, 1.45f, .045f}, {side * .84f, 1.5f, -.105f}, steel);
        box({.032f, 1.17f, .018f}, {side * .70f, 1.53f, -.151f}, midnight);
        box({.018f, .43f, .01f}, {side * .70f, 2.00f, -.172f}, cyan);
    }
    for (int row = 0; row < 5; ++row)
        box({.59f, .018f, .024f}, {0.f, .67f + .18f * row, -.15f}, steel);
    box({.57f, .14f, .025f}, {0.f, 2.65f, -.137f}, midnight);
    for (int segment = 0; segment < 6; ++segment)
        box({.068f, .035f, .012f}, {-.45f + .18f * segment, 2.65f, -.168f},
            segment == 0 ? amber : cyan);
    box({.76f, .055f, .045f}, {0.f, 2.92f, -.105f}, steel);
    box({.76f, .055f, .045f}, {0.f, .055f, -.105f}, steel);
    fuhgame::project::ModelMesh model;
    model.name = "station-bulkhead";
    model.frames.push_back(std::move(mesh));
    model.materials = {{{shell.x, shell.y, shell.z}, "iron"},
                       {{steel.x, steel.y, steel.z}, "iron"},
                       {{cyan.x, cyan.y, cyan.z}, "glow"},
                       {{amber.x, amber.y, amber.z}, "glow"}};
    return model;
}
/// Portal fascia: service grille, structural rails and a recessed,
/// segmented status motif. Local origin is its lower edge; when placed
/// above the portal its geometry stays outside the player's capsule.
inline fuhgame::project::ModelMesh stationPortalHeader() {
    using namespace fuhgl::render;
    using detail::Vec3;
    MeshData mesh;
    const Vec3 shell{.075f, .105f, .135f}, steel{.34f, .42f, .47f};
    const Vec3 dark{.035f, .065f, .085f}, cyan{.09f, .85f, .92f}, amber{.94f, .48f, .10f};
    const auto box = [&](Vec3 half, Vec3 center, Vec3 color) {
        detail::appendPart(mesh, shapes::boxData(half, color), center);
    };
    box({1.12f,.18f,.12f}, {0.f,.18f,0.f}, shell);
    box({1.08f,.025f,.045f}, {0.f,.025f,-.13f}, steel);
    box({1.08f,.025f,.045f}, {0.f,.335f,-.13f}, steel);
    box({.76f,.096f,.020f}, {0.f,.18f,-.125f}, dark);
    for (int rib = 0; rib < 9; ++rib)
        box({.025f,.08f,.022f}, {-.64f+.16f*rib,.18f,-.155f}, steel);
    for (float side : {-1.f,1.f}) {
        box({.08f,.08f,.02f}, {side*.92f,.18f,-.135f}, dark);
        box({.05f,.04f,.022f}, {side*.92f,.18f,-.16f}, side < 0.f ? amber : cyan);
    }
    fuhgame::project::ModelMesh model;
    model.name = "station-portal-header";
    model.frames.push_back(std::move(mesh));
    model.materials = {{{shell.x,shell.y,shell.z},"iron"},
                       {{steel.x,steel.y,steel.z},"iron"},
                       {{cyan.x,cyan.y,cyan.z},"glow"},
                       {{amber.x,amber.y,amber.z},"glow"}};
    return model;
}
} // namespace nachtsignal

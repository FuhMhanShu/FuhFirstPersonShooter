#include "../src/device_model.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>

int main() {
    using namespace nachtsignal;
    const auto first = deviceModel();
    const auto second = deviceModel();
    const auto shown = deviceViewModel(PulseDevice{});
    if (first.name != shown.model || first.name != second.name ||
        first.frames.size() != devicePoses.size() || second.frames.size() != devicePoses.size() ||
        first.solid != fuhgame::project::ModelSolid::No || !first.surface.vertices.empty() ||
        shown.frame != 0 || shown.height <= 0.f || shown.height > .45f) return 1;
    const auto& mesh = first.frames.front();
    const auto& repeated = second.frames.front();
    if (mesh.vertices != repeated.vertices || mesh.indices != repeated.indices ||
        mesh.vertices.empty() || mesh.vertices.size() % mesh.kFloatsPerVertex != 0 ||
        mesh.indices.empty() || mesh.indices.size() % 3 != 0 ||
        mesh.indices.size() / 3 > 1000) return 1;
    for (auto index : mesh.indices) if (index >= mesh.vertexCount()) return 1;
    float minX = std::numeric_limits<float>::max(), maxX = -minX;
    float minY = minX, maxY = maxX, minZ = minX, maxZ = maxX;
    unsigned signalVertices = 0, safetyVertices = 0, leftGlove = 0, rightGlove = 0;
    for (std::size_t i = 0; i < mesh.vertices.size(); i += mesh.kFloatsPerVertex) {
        const auto* v = mesh.vertices.data() + i;
        for (int j = 0; j < mesh.kFloatsPerVertex; ++j) if (!std::isfinite(v[j])) return 1;
        minX = std::min(minX, v[0]); maxX = std::max(maxX, v[0]);
        minY = std::min(minY, v[1]); maxY = std::max(maxY, v[1]);
        minZ = std::min(minZ, v[2]); maxZ = std::max(maxZ, v[2]);
        const float normalLengthSquared = v[3]*v[3] + v[4]*v[4] + v[5]*v[5];
        if (std::abs(normalLengthSquared - 1.f) > .001f ||
            v[6] < 0.f || v[6] > 1.f || v[7] < 0.f || v[7] > 1.f ||
            v[8] < 0.f || v[8] > 1.f) return 1;
        if (v[7] > .8f && v[8] > .8f) ++signalVertices;
        if (v[6] > .9f && v[7] > .5f && v[8] < .2f) ++safetyVertices;
        if (v[6] == .28f && v[7] == .25f && v[8] == .20f) {
            if (v[0] < -.13f) ++leftGlove;
            if (v[0] > .13f) ++rightGlove;
        }
    }
    // Tight bounds keep the screen and both hands inside the authored viewport
    // framing, except for the deliberately cropped cuffs at the bottom.
    if (minX > -.4f || maxX < .4f || minX < -.65f || maxX > .65f ||
        minY > 0.f || minY < -.15f || maxY < .55f || maxY > .75f ||
        minZ < -.35f || maxZ > .55f || maxZ < .4f ||
        signalVertices < 96 || safetyVertices < 48 || leftGlove < 96 || rightGlove < 96) return 1;
    // Every authored pose shares exactly the same topology and vertex
    // colours. Rigid transforms preserve normalized normals and bounded
    // geometry; duplicate/corrupt poses cannot silently pass.
    for (std::size_t frame = 1; frame < first.frames.size(); ++frame) {
        const auto& posed = first.frames[frame];
        if (posed.vertices.size() != mesh.vertices.size() || posed.indices != mesh.indices ||
            posed.vertices != second.frames[frame].vertices || posed.vertices == mesh.vertices ||
            posed.vertices == first.frames[frame-1].vertices) return 1;
        for (std::size_t i = 0; i < posed.vertices.size(); i += mesh.kFloatsPerVertex) {
            const auto* v = posed.vertices.data() + i;
            const auto* original = mesh.vertices.data() + i;
            for (int j = 0; j < mesh.kFloatsPerVertex; ++j) {
                if (!std::isfinite(v[j]) || (j >= 6 && v[j] != original[j])) return 1;
            }
            const float lengthSquared = v[3]*v[3] + v[4]*v[4] + v[5]*v[5];
            if (std::abs(lengthSquared - 1.f) > .001f ||
                std::abs(v[0]) > .75f || v[1] < -.25f || v[1] > .85f || v[2] != original[2]) return 1;
        }
    }
    PulseDevice device;
    const auto viewportUnchanged = [&](const fuhgame::hud::HudViewModel& view) {
        return view.model == shown.model && view.frame < first.frames.size() &&
            view.height == shown.height && view.aspect == shown.aspect && view.tall == shown.tall &&
            view.turn == devicePoses[view.frame].turn;
    };
    if (device.pulse() != PulseDevice::PulseResult::Emitted) return 1;
    const auto recovery = deviceViewModel(device);
    if (!viewportUnchanged(recovery) || recovery.frame != recoveryFirstPose) return 1;
    device.advance(PulseDevice::recoveryTicks);
    if (device.beginCharge() != PulseDevice::ChargeResult::Started) return 1;
    const auto charge = deviceViewModel(device);
    if (!viewportUnchanged(charge) || charge.frame != chargeFirstPose) return 1;
    device.advance(PulseDevice::chargeTicks);
    if (!viewportUnchanged(deviceViewModel(device)) || deviceViewModel(device).frame != readyPose) return 1;
    std::cout << first.name << ": " << mesh.vertexCount() << " vertices, "
              << mesh.indices.size() / 3 << " triangles; paired gloves, bounds, normals, colour and determinism passed\n";
    return 0;
}

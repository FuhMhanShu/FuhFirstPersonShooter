#include <fuhgame/project/manifest.hpp>
#include <fuhgame/project/audio_definition.hpp>
#include <fuhgame/audio/synth.hpp>

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

/// Parse the actual project and all its original effect recipes using the
/// pinned engine, then verify deterministic, finite, audible PCM samples.
/// This catches schema errors before starting a graphics or audio device.
int main(int argc, char** argv) {
    using namespace fuhgame;
    if (argc != 2) return 1;
    const std::filesystem::path root(argv[1]);
    std::string error;
    const auto fail = [&](const std::string& context) {
        std::cerr << context << ": " << error << '\n';
        return 1;
    };
    project::Manifest manifest;
    project::AudioDefinition definition;
    if (!project::loadManifest(root, manifest, error) ||
        !project::loadAudioDefinition(root, manifest, definition, error))
        return fail("Project/audio definition");
    if (definition.cues.size() != 4 || !definition.music.empty()) return fail("Expected four effects only");
    for (const auto& [id, cue] : definition.cues) {
        if (cue.files.size() != 1) return fail(id + " expected one recipe");
        std::ifstream input(root / cue.files.front());
        if (!input) return fail(id + " missing recipe");
        const std::string bytes((std::istreambuf_iterator<char>(input)), {});
        fuhglgraphics::io::Json json;
        audio::SynthRecipe recipe;
        if (!fuhglgraphics::io::parseJson(bytes, json, &error) ||
            !audio::parseSynth(json, recipe, error))
            return fail(id + " invalid recipe");
        const auto first = audio::renderSynth(recipe);
        const auto second = audio::renderSynth(recipe);
        if (first.samples.empty() || first.samples != second.samples ||
            first.durationSeconds() <= 0.f || first.durationSeconds() > 1.f)
            return fail(id + " invalid duration/determinism");
        float peak = 0.f;
        for (const float sample : first.samples) {
            if (!std::isfinite(sample)) return fail(id + " nonfinite sample");
            peak = std::max(peak, std::abs(sample));
        }
        if (peak < .1f || peak > 1.01f) return fail(id + " invalid PCM peak");
        std::cout << id << ": " << first.durationSeconds() << " s, peak " << peak << '\n';
    }
    return 0;
}

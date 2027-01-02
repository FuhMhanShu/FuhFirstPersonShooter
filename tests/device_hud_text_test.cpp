#include <fuhgame/hud/game_hud.hpp>
#include <fuhgame/runtime/texts.hpp>

#include <filesystem>
#include <iostream>
#include <string>
#include <utility>

/// The actual compact HUD renderer permits two lines at size 10, and shrinks
/// its title no lower than size 9. Verify all real translations against that
/// existing engine layout and pixel font, without creating a graphics context.
int main(int argc, char** argv) {
    using namespace fuhgame;
    if (argc != 2) return 1;
    std::string error;
    if (!runtime::loadTexts(std::filesystem::path(argv[1]), error)) {
        std::cerr << error << '\n';
        return 2;
    }
    const auto font = hud::pixelHudFont();
    int failures = 0;
    for (const char* language : {"de", "en"}) {
        if (!runtime::setLanguage(language)) return 3;
        const auto controls = runtime::text("device.controls");
        if (controls.find("/F") == std::string::npos || controls.find("R:") == std::string::npos)
            return 4; // both keyboard options must remain in the visible instructions
        for (const auto& [width, height] : {std::pair{640, 360}, {960, 540}, {1280, 720}}) {
            hud::GameHud display;
            display.style.compact = true;
            display.info.emplace();
            const auto layout = hud::layoutGameHud(display, font, width, height);
            const float scale = layout.scale;
            // HudRenderer's compact portrait uses 42 units + 19 units for padding.
            const float room = layout.info.w - 61.f * scale;
            const auto lines = font.wrap(controls, 10.f * scale, room);
            if (lines.size() != 2 || lines.back().find("R:") == std::string::npos) {
                std::cerr << language << ": loading hint would wrap out of its two lines\n";
                ++failures;
            }
            for (const auto& line : lines)
                if (font.textWidth(line, 10.f * scale) > room + .01f) {
                    std::cerr << language << ": control line overflows: " << line << '\n';
                    ++failures;
                }
            for (const char* key : {"device.ready", "device.charging", "device.recovering", "device.empty", "device.sentry-disabled"}) {
                const auto title = std::string(key) == "device.sentry-disabled" ? runtime::text(key) :
                    runtime::text("device.name") + " " + runtime::text(key);
                if (font.textWidth(title, 9.f * scale) > room + .01f) {
                    std::cerr << language << ": title exceeds compact HUD width: " << title << '\n';
                    ++failures;
                }
            }
        }
    }
    if (!failures) std::cout << "Compact HUD controls and all DE/EN device states fit\n";
    return failures ? 1 : 0;
}

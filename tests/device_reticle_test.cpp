#include "../src/device_reticle.hpp"

#include <cmath>
#include <iostream>
#include <utility>

int main() {
    using namespace fuhgame;
    const auto marker = nachtsignal::deviceReticle();
    const auto picture = nachtsignal::deviceReticlePicture();
    if (picture.name != marker.picture || picture.size != 64 || picture.height != 0 ||
        picture.rgba.size() != 64u * 64u * 4u) return 1;
    const auto pixel = [&](int x, int y) { return &picture.rgba[(y * picture.size + x) * 4]; };
    // Opaque mint arms, open aim point and transparent corners; verify the
    // game-authored art rather than substituting a demo picture.
    for (const auto& [x, y] : {std::pair{16, 32}, {48, 32}, {32, 16}, {32, 48}}) {
        const auto* rgba = pixel(x, y);
        if (rgba[0] < 170 || rgba[1] < 245 || rgba[2] < 210 || rgba[3] != 255) return 2;
    }
    if (pixel(32, 32)[3] != 0 || pixel(0, 0)[3] != 0 ||
        pixel(16, 37)[3] < 128 || pixel(16, 37)[0] > 30) return 3;
    const auto font = hud::pixelHudFont();
    for (const auto& [width, height] : {std::pair{640, 360}, {960, 540}, {1280, 720}}) {
        hud::GameHud display;
        display.style.compact = true;
        display.reticle = marker;
        const auto layout = hud::layoutGameHud(display, font, width, height);
        if (layout.reticle.w <= 0.f || layout.reticle.w != layout.reticle.h ||
            std::abs(layout.reticle.x + layout.reticle.w * .5f - width * .5f) > .01f ||
            std::abs(layout.reticle.y + layout.reticle.h * .5f - height * .5f) > .01f ||
            hud::hudCovers(display, layout, width * .5f, height * .5f)) return 4;
        display.dialog.emplace();
        if (hud::layoutGameHud(display, font, width, height).reticle.w != 0.f) return 5;
    }
    std::cout << "KAL-6 marker: transparent centre, four arms, dark rim, centred and non-interactive\n";
}

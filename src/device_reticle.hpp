#pragma once

#include <fuhgame/hud/game_hud.hpp>

namespace nachtsignal {

/// Open centre marker for the fictional KAL-6. Uses the engine's existing
/// HudPainter and transparent RGBA; no new renderer or input handling.
inline constexpr const char* reticlePictureId = "kal6-sight";
inline fuhgame::hud::HudReticle deviceReticle() {
    return {reticlePictureId, 28.f};
}

inline fuhgame::hud::HudPicture deviceReticlePicture() {
    using Painter = fuhgame::hud::HudPainter;
    Painter painter(64);
    const Painter::Colour shadow{.035f, .065f, .080f};
    const Painter::Colour light{.70f, .98f, .85f};
    // Keep the object of interest visible. A dark rim provides contrast
    // against pale station walls as well as dark corridors.
    const auto arm = [&](Painter::Point from, Painter::Point to) {
        painter.stroke(from, to, .19f, shadow).stroke(from, to, .11f, light);
    };
    arm({.16f, .50f}, {.32f, .50f});
    arm({.68f, .50f}, {.84f, .50f});
    arm({.50f, .16f}, {.50f, .32f});
    arm({.50f, .68f}, {.50f, .84f});
    return painter.picture(reticlePictureId);
}

} // namespace nachtsignal

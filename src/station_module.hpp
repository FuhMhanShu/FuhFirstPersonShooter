#pragma once

#include <fuhgame/project/native_modules.hpp>

namespace nachtsignal {

/// Register the game-owned systems through the documented native module
/// interface, shared by the standalone Player and editor.
fuhgame::project::NativeModule stationModule();

} // namespace nachtsignal

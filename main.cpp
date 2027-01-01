#include <fuhgame/host/desktop.hpp>
#include "src/station_module.hpp"
#include <iostream>
#include <utility>
#include <string>
#include <vector>

// Game-owned entry point. The engine provides both desktop hosts; the same
// module catalog will be shared by editor play and the standalone player.
int main(int argc, char** argv) {
    fuhgame::project::NativeModuleCatalog catalog;
    std::string error;
    if (!catalog.add(nachtsignal::stationModule(), error)) {
        std::cerr << error << '\n';
        return 1;
    }
    if (argc > 1 && std::string(argv[1]) == "--editor") {
        std::vector<char*> arguments{argv[0]};
        arguments.insert(arguments.end(), argv + 2, argv + argc);
        const auto count = static_cast<int>(arguments.size());
        arguments.push_back(nullptr);
        return fuhgame::host::runEditor(count, arguments.data(), std::move(catalog));
    }
    return fuhgame::host::runPlayer(argc, argv, std::move(catalog));
}

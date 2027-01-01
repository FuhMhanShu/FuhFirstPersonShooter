#include <fuhgame/host/desktop.hpp>
#include <string>
#include <vector>

// Game-owned entry point. The engine provides both desktop hosts; the same
// module catalog will be shared by editor play and the standalone player.
int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "--editor") {
        std::vector<char*> arguments{argv[0]};
        arguments.insert(arguments.end(), argv + 2, argv + argc);
        const auto count = static_cast<int>(arguments.size());
        arguments.push_back(nullptr);
        return fuhgame::host::runEditor(count, arguments.data());
    }
    return fuhgame::host::runPlayer(argc, argv);
}

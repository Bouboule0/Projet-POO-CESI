#pragma once

#include <chrono>
#include <cstddef>
#include <optional>

namespace life {

class Game;

class Application {
public:
    int run(int argc, char* argv[]) const;

private:
    static void printUsage(const char* executable);

    // Runs the SFML window. Without maxIterations (infinite mode) the
    // simulation only stops when the player closes the window.
    static void runGraphical(Game& game,
                             std::optional<std::size_t> maxIterations,
                             std::chrono::milliseconds interval);
};

} // namespace life

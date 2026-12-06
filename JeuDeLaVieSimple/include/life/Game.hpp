#pragma once

#include "life/Grid.hpp"
#include "life/Rule.hpp"

#include <cstddef>

namespace life {

class Game {
public:
    Game(Grid initialGrid, const Rule& rule);

    // Returns true if at least one cell changed during this generation.
    bool step();

    [[nodiscard]] const Grid& grid() const { return grid_; }
    [[nodiscard]] std::size_t iteration() const { return iteration_; }
    [[nodiscard]] bool isStable() const { return stable_; }

private:
    Grid grid_;             // Composition: a game owns its grid.
    const Rule& rule_;      // The rule is supplied by the caller.
    std::size_t iteration_ = 0;
    bool stable_ = false;
};

} // namespace life

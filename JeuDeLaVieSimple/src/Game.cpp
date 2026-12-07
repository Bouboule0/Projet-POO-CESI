#include "life/Game.hpp"

#include <utility>

namespace life {

Game::Game(Grid initialGrid, const Rule& rule)
    : grid_(std::move(initialGrid)), rule_(rule) {}

bool Game::step() {
    Grid next = grid_.nextGeneration(rule_);
    const bool changed = !grid_.sameState(next);
    grid_ = std::move(next);
    ++iteration_;
    stable_ = !changed;
    return changed;
}

} // namespace life

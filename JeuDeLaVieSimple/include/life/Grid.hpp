#pragma once

#include "life/Cell.hpp"
#include "life/Rule.hpp"

#include <cstddef>
#include <vector>

namespace life {

class Grid {
public:
    Grid(std::size_t rows, std::size_t columns);

    [[nodiscard]] std::size_t rows() const { return cells_.size(); }
    [[nodiscard]] std::size_t columns() const { return cells_.front().size(); }

    [[nodiscard]] const Cell& at(std::size_t row,
                                 std::size_t column) const;
    void setAlive(std::size_t row, std::size_t column, bool alive);

    [[nodiscard]] std::size_t aliveNeighbors(std::size_t row,
                                             std::size_t column) const;
    [[nodiscard]] Grid nextGeneration(const Rule& rule) const;
    [[nodiscard]] bool sameState(const Grid& other) const;

private:
    std::vector<std::vector<Cell>> cells_;
};

} // namespace life

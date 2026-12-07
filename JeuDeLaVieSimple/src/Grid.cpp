#include "life/Grid.hpp"

#include <stdexcept>

namespace life {

Grid::Grid(std::size_t rows, std::size_t columns) {
    if (rows == 0 || columns == 0) {
        throw std::invalid_argument("La grille doit avoir des dimensions positives.");
    }
    cells_.assign(rows, std::vector<Cell>(columns));
}

const Cell& Grid::at(std::size_t row, std::size_t column) const {
    if (row >= rows() || column >= columns()) {
        throw std::out_of_range("Position en dehors de la grille.");
    }
    return cells_[row][column];
}

void Grid::setAlive(std::size_t row, std::size_t column, bool alive) {
    if (row >= rows() || column >= columns()) {
        throw std::out_of_range("Position en dehors de la grille.");
    }
    cells_[row][column].setAlive(alive);
}

std::size_t Grid::aliveNeighbors(std::size_t row,
                                 std::size_t column) const {
    if (row >= rows() || column >= columns()) {
        throw std::out_of_range("Position en dehors de la grille.");
    }

    std::size_t count = 0;
    for (int rowOffset = -1; rowOffset <= 1; ++rowOffset) {
        for (int columnOffset = -1; columnOffset <= 1; ++columnOffset) {
            if (rowOffset == 0 && columnOffset == 0) {
                continue;
            }

            const auto neighborRow = static_cast<long long>(row) + rowOffset;
            const auto neighborColumn =
                static_cast<long long>(column) + columnOffset;

            if (neighborRow < 0 || neighborColumn < 0 ||
                neighborRow >= static_cast<long long>(rows()) ||
                neighborColumn >= static_cast<long long>(columns())) {
                continue;
            }

            if (at(static_cast<std::size_t>(neighborRow),
                   static_cast<std::size_t>(neighborColumn)).isAlive()) {
                ++count;
            }
        }
    }
    return count;
}

Grid Grid::nextGeneration(const Rule& rule) const {
    Grid next(rows(), columns());

    for (std::size_t row = 0; row < rows(); ++row) {
        for (std::size_t column = 0; column < columns(); ++column) {
            const bool nextAlive =
                rule.nextAlive(at(row, column).isAlive(),
                               aliveNeighbors(row, column));
            next.setAlive(row, column, nextAlive);
        }
    }
    return next;
}

bool Grid::sameState(const Grid& other) const {
    if (rows() != other.rows() || columns() != other.columns()) {
        return false;
    }

    for (std::size_t row = 0; row < rows(); ++row) {
        for (std::size_t column = 0; column < columns(); ++column) {
            if (at(row, column).isAlive() !=
                other.at(row, column).isAlive()) {
                return false;
            }
        }
    }
    return true;
}

} // namespace life

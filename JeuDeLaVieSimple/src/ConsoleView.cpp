#include "life/ConsoleView.hpp"

#include "life/Grid.hpp"

namespace life {

void ConsoleView::render(const Grid& grid) {
    for (std::size_t row = 0; row < grid.rows(); ++row) {
        for (std::size_t column = 0; column < grid.columns(); ++column) {
            output_ << (grid.at(row, column).isAlive() ? 1 : 0);
            if (column + 1 < grid.columns()) {
                output_ << ' ';
            }
        }
        output_ << '\n';
    }
    output_ << '\n';
}

} // namespace life

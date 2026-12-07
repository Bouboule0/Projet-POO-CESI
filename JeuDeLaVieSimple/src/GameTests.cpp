#include "life/GameTests.hpp"

#include "life/Game.hpp"
#include "life/Rule.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace life {
namespace {

Grid makeGrid(const std::vector<std::string>& rows) {
    Grid grid(rows.size(), rows.front().size());
    for (std::size_t row = 0; row < rows.size(); ++row) {
        for (std::size_t column = 0; column < rows[row].size(); ++column) {
            grid.setAlive(row, column, rows[row][column] == '1');
        }
    }
    return grid;
}

} // namespace

bool testGridAfterIterations(const Grid& initial,
                             const Grid& expected,
                             std::size_t iterations) {
    const ConwayRule rule;
    Game game(initial, rule);
    for (std::size_t step = 0; step < iterations; ++step) {
        game.step();
    }
    return game.grid().sameState(expected);
}

bool runGameTests(std::ostream& output) {
    bool allPassed = true;
    const auto check = [&output, &allPassed](const std::string& name,
                                             bool passed) {
        output << (passed ? "[OK] " : "[ECHEC] ") << name << '\n';
        allPassed = allPassed && passed;
    };

    const Grid block = makeGrid({
        "00000", "00110", "00110", "00000", "00000"
    });
    check("Le bloc reste stable",
          testGridAfterIterations(block, block, 8));

    const Grid horizontal = makeGrid({
        "00000", "00000", "01110", "00000", "00000"
    });
    const Grid vertical = makeGrid({
        "00000", "00100", "00100", "00100", "00000"
    });
    check("Le clignotant tourne apres une generation",
          testGridAfterIterations(horizontal, vertical, 1));
    check("Le clignotant revient apres deux generations",
          testGridAfterIterations(horizontal, horizontal, 2));

    const Grid empty = makeGrid({"000", "000", "000"});
    check("La grille vide reste vide",
          testGridAfterIterations(empty, empty, 4));

    return allPassed;
}

} // namespace life

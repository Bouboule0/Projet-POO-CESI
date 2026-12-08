#include "life/GameTests.hpp"

#include "life/Cell.hpp"
#include "life/Game.hpp"
#include "life/GridFile.hpp"
#include "life/Rule.hpp"
#include "life/SimulationControl.hpp"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace life {
namespace {

using std::chrono::milliseconds;

// Builds a grid from text rows: '1' = alive, anything else = dead.
Grid makeGrid(const std::vector<std::string>& rows) {
    Grid grid(rows.size(), rows.front().size());
    for (std::size_t row = 0; row < rows.size(); ++row) {
        for (std::size_t column = 0; column < rows[row].size(); ++column) {
            grid.setAlive(row, column, rows[row][column] == '1');
        }
    }
    return grid;
}

// True if calling action() throws an exception of type Exception.
template <typename Exception, typename Action>
bool throws(Action action) {
    try {
        action();
    } catch (const Exception&) {
        return true;
    } catch (...) {
        return false;
    }
    return false;
}

// Prints one line per test and counts the successes.
class TestReport {
public:
    explicit TestReport(std::ostream& output) : output_(output) {}

    void section(const std::string& name) {
        output_ << "\n== " << name << " ==\n";
    }

    void check(const std::string& name, bool passed) {
        ++total_;
        if (passed) {
            ++passed_;
        }
        output_ << (passed ? "[OK] " : "[ECHEC] ") << name << '\n';
    }

    bool summary() {
        output_ << '\n' << passed_ << '/' << total_ << " tests reussis\n";
        return passed_ == total_;
    }

private:
    std::ostream& output_;
    int total_ = 0;
    int passed_ = 0;
};

// ---------------------------------------------------------------- Cell

void testCell(TestReport& report) {
    report.section("Cell");

    Cell cell;
    report.check("Une cellule est morte a sa creation", !cell.isAlive());

    cell.setAlive(true);
    const bool aliveAfterSet = cell.isAlive();
    cell.setAlive(false);
    report.check("setAlive() rend la cellule vivante puis morte",
                 aliveAfterSet && !cell.isAlive());
}

// ---------------------------------------------------------------- Rule

void testRule(TestReport& report) {
    report.section("ConwayRule");

    const ConwayRule conway;
    const Rule& rule = conway;  // Used through the base class.

    report.check("Une cellule morte avec 3 voisines nait",
                 rule.nextAlive(false, 3) && !rule.nextAlive(false, 2));
    report.check("Une cellule vivante avec 2 ou 3 voisines survit",
                 rule.nextAlive(true, 2) && rule.nextAlive(true, 3));
    report.check("Une cellule vivante avec moins de 2 ou plus de 3 voisines meurt",
                 !rule.nextAlive(true, 1) && !rule.nextAlive(true, 4));
}

// ---------------------------------------------------------------- Grid

void testGrid(TestReport& report) {
    report.section("Grid");

    const Grid grid(4, 7);
    bool allDead = grid.rows() == 4 && grid.columns() == 7;
    for (std::size_t row = 0; row < grid.rows(); ++row) {
        for (std::size_t column = 0; column < grid.columns(); ++column) {
            allDead = allDead && !grid.at(row, column).isAlive();
        }
    }
    report.check("Une nouvelle grille a la bonne taille et des cellules mortes",
                 allDead);

    report.check("Une taille nulle ou un acces hors de la grille sont refuses",
                 throws<std::invalid_argument>([] { Grid(0, 5); }) &&
                 throws<std::out_of_range>([&grid] { (void)grid.at(4, 0); }));

    const Grid full = makeGrid({"111", "111", "111"});
    report.check("aliveNeighbors() : 8 au centre, 5 sur un bord, 3 dans un coin",
                 full.aliveNeighbors(1, 1) == 8 &&
                 full.aliveNeighbors(0, 1) == 5 &&
                 full.aliveNeighbors(0, 0) == 3);

    const Grid blinker = makeGrid({"000", "111", "000"});
    const Grid next = blinker.nextGeneration(ConwayRule());
    report.check("nextGeneration() calcule la suite sans modifier l'original",
                 next.sameState(makeGrid({"010", "010", "010"})) &&
                 blinker.sameState(makeGrid({"000", "111", "000"})));
}

// ---------------------------------------------------------------- Game

void testGame(TestReport& report) {
    report.section("Game");

    const ConwayRule rule;

    Game game(makeGrid({"000", "111", "000"}), rule);
    const bool startsAtZero = game.iteration() == 0;
    game.step();
    game.step();
    report.check("iteration() compte les appels a step()",
                 startsAtZero && game.iteration() == 2);

    Game moving(makeGrid({"000", "111", "000"}), rule);
    Game still(makeGrid({"0000", "0110", "0110", "0000"}), rule);
    report.check("step() indique si la grille a change",
                 moving.step() && !still.step());

    report.check("isStable() devient vrai quand la grille ne change plus",
                 !moving.isStable() && still.isStable());
}

// ----------------------------------------------- Grille a l'iteration t

void testIterations(TestReport& report) {
    report.section("Grille a l'iteration t");

    const Grid block = makeGrid({
        "00000", "00110", "00110", "00000", "00000"
    });
    report.check("Le bloc reste stable apres 8 generations",
                 testGridAfterIterations(block, block, 8));

    const Grid horizontal = makeGrid({
        "00000", "00000", "01110", "00000", "00000"
    });
    const Grid vertical = makeGrid({
        "00000", "00100", "00100", "00100", "00000"
    });
    report.check("Le clignotant devient vertical apres 1 generation",
                 testGridAfterIterations(horizontal, vertical, 1));
    report.check("Le clignotant revient a l'horizontale apres 2 generations",
                 testGridAfterIterations(horizontal, horizontal, 2));

    const Grid glider = makeGrid({
        "0000000", "0010000", "0001000", "0111000",
        "0000000", "0000000", "0000000"
    });
    const Grid gliderMoved = makeGrid({
        "0000000", "0000000", "0001000", "0000100",
        "0011100", "0000000", "0000000"
    });
    report.check("Le planeur se decale d'une case en diagonale en 4 generations",
                 testGridAfterIterations(glider, gliderMoved, 4));
}

// ---------------------------------------------------------------- GridFile

void testGridFile(TestReport& report) {
    report.section("GridFile");

    const auto folder =
        std::filesystem::temp_directory_path() / "jeu-de-la-vie-tests";
    std::filesystem::create_directories(folder);

    const Grid grid = makeGrid({"0101", "1100", "0011"});
    const auto saved = folder / "sauvegarde.txt";
    GridFile::save(grid, saved);
    report.check("save() puis load() redonne la meme grille",
                 GridFile::load(saved).sameState(grid));

    const auto invalid = folder / "invalide.txt";
    std::ofstream(invalid) << "1 2\n0 2\n";
    report.check("load() refuse un fichier absent ou une valeur autre que 0/1",
                 throws<std::runtime_error>([&folder] {
                     (void)GridFile::load(folder / "absent.txt");
                 }) &&
                 throws<std::runtime_error>([&invalid] {
                     (void)GridFile::load(invalid);
                 }));

    std::filesystem::remove_all(folder);
}

// ---------------------------------------------------- SimulationControl

void testSimulationControl(TestReport& report) {
    report.section("SimulationControl");

    SimulationControl control(milliseconds(150));
    control.faster();
    const auto afterFaster = control.interval();
    control.slower();
    report.check("faster() reduit l'intervalle et slower() l'augmente",
                 afterFaster < milliseconds(150) &&
                 control.interval() > afterFaster);

    for (int i = 0; i < 100; ++i) {
        control.faster();
    }
    const auto fastest = control.interval();
    for (int i = 0; i < 100; ++i) {
        control.slower();
    }
    report.check("L'intervalle reste entre 20 et 2000 ms",
                 fastest == SimulationControl::minInterval &&
                 control.interval() == SimulationControl::maxInterval);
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
    TestReport report(output);
    testCell(report);
    testRule(report);
    testGrid(report);
    testGame(report);
    testIterations(report);
    testGridFile(report);
    testSimulationControl(report);
    return report.summary();
}

} // namespace life

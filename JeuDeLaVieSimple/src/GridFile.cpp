#include "life/GridFile.hpp"

#include <fstream>
#include <stdexcept>
#include <string>

namespace life {

Grid GridFile::load(const std::filesystem::path& path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Impossible d'ouvrir le fichier : " +
                                 path.string());
    }

    long long parsedRows = 0;
    long long parsedColumns = 0;
    if (!(input >> parsedRows >> parsedColumns) ||
        parsedRows <= 0 || parsedColumns <= 0) {
        throw std::runtime_error(
            "La premiere ligne doit contenir deux dimensions positives.");
    }

    Grid grid(static_cast<std::size_t>(parsedRows),
              static_cast<std::size_t>(parsedColumns));

    for (std::size_t row = 0; row < grid.rows(); ++row) {
        for (std::size_t column = 0; column < grid.columns(); ++column) {
            int value = -1;
            if (!(input >> value) || (value != 0 && value != 1)) {
                throw std::runtime_error(
                    "Chaque cellule doit etre representee par 0 ou 1.");
            }
            grid.setAlive(row, column, value == 1);
        }
    }

    std::string extra;
    if (input >> extra) {
        throw std::runtime_error(
            "Le fichier contient des valeurs apres la grille.");
    }
    return grid;
}

void GridFile::save(const Grid& grid,
                    const std::filesystem::path& path) {
    if (path.has_parent_path()) {
        std::filesystem::create_directories(path.parent_path());
    }

    std::ofstream output(path);
    if (!output) {
        throw std::runtime_error("Impossible d'ecrire le fichier : " +
                                 path.string());
    }

    output << grid.rows() << ' ' << grid.columns() << '\n';
    for (std::size_t row = 0; row < grid.rows(); ++row) {
        for (std::size_t column = 0; column < grid.columns(); ++column) {
            output << (grid.at(row, column).isAlive() ? 1 : 0);
            if (column + 1 < grid.columns()) {
                output << ' ';
            }
        }
        output << '\n';
    }
}

} // namespace life

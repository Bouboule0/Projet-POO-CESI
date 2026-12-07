#include "life/Application.hpp"

#include "life/ConsoleView.hpp"
#include "life/Game.hpp"
#include "life/GameTests.hpp"
#include "life/GridFile.hpp"
#include "life/Rule.hpp"
#include "life/SfmlView.hpp"
#include "life/SimulationControl.hpp"

#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>

#include <chrono>
#include <filesystem>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>

namespace life {
namespace {

std::size_t readCount(const char* text, const std::string& name) {
    std::size_t used = 0;
    long long value = -1;
    try {
        value = std::stoll(text, &used);
    } catch (const std::logic_error&) {
        used = 0;
    }
    if (used != std::string(text).size() || value < 0) {
        throw std::invalid_argument(name + " doit etre un entier positif.");
    }
    return static_cast<std::size_t>(value);
}

// Returns no value for the infinite mode ("infini"), otherwise the maximum
// number of generations.
std::optional<std::size_t> readIterations(const char* text) {
    if (std::string(text) == "infini") {
        return std::nullopt;
    }
    return readCount(text, "Le nombre d'iterations (ou \"infini\")");
}

} // namespace

void Application::printUsage(const char* executable) {
    std::cout
        << "Utilisation :\n"
        << "  " << executable
        << " <fichier-grille> <console|gui> [iterations|infini] [intervalle-ms]\n"
        << "  " << executable << " --test\n\n"
        << "Exemples :\n"
        << "  " << executable << " data/glider.txt console 10\n"
        << "  " << executable << " data/glider.txt gui 500 150\n"
        << "  " << executable << " data/glider.txt gui infini 150\n"
        << "Le mode infini n'est disponible qu'en mode gui.\n"
        << "Dans la fenetre : + ou Haut accelere, - ou Bas ralentit,\n"
        << "Espace met en pause, Echap arrete la simulation.\n";
}

void Application::runGraphical(Game& game,
                               std::optional<std::size_t> maxIterations,
                               std::chrono::milliseconds interval) {
    const bool infinite = !maxIterations.has_value();
    const auto limitReached = [&game, &maxIterations] {
        return maxIterations.has_value() &&
               (game.isStable() || game.iteration() >= *maxIterations);
    };

    SfmlView view;
    SimulationControl control(interval);
    sf::Clock clock;
    bool finished = limitReached();

    view.render(game.grid());
    view.showStatus(game.iteration(), control, infinite, finished);

    while (view.isOpen()) {
        // Speed and pause are read on every loop turn, so a key press
        // takes effect immediately.
        view.processEvents(control);
        if (!view.isOpen()) {
            break;
        }

        if (control.isPaused() || finished) {
            clock.restart();
        } else if (clock.getElapsedTime() >= sf::milliseconds(
                       static_cast<int>(control.interval().count()))) {
            game.step();
            view.render(game.grid());
            clock.restart();
            // In infinite mode the game keeps running even when the grid
            // is stable: only the player decides when to stop.
            finished = limitReached();
        }

        view.showStatus(game.iteration(), control, infinite, finished);
        // Avoid using 100 % of a CPU core while waiting.
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}

int Application::run(int argc, char* argv[]) const {
    try {
        if (argc == 2 && std::string(argv[1]) == "--test") {
            return runGameTests(std::cout) ? 0 : 1;
        }
        if (argc == 2 && std::string(argv[1]) == "--help") {
            printUsage(argv[0]);
            return 0;
        }
        if (argc < 3 || argc > 5) {
            printUsage(argv[0]);
            return 1;
        }

        const std::filesystem::path inputPath = argv[1];
        const std::string mode = argv[2];
        const std::optional<std::size_t> maxIterations =
            argc >= 4 ? readIterations(argv[3])
                      : std::optional<std::size_t>(1000);
        const bool infinite = !maxIterations.has_value();
        const std::chrono::milliseconds interval(
            argc >= 5 ? readCount(argv[4], "L'intervalle") : 150);
        if (interval < SimulationControl::minInterval ||
            interval > SimulationControl::maxInterval) {
            throw std::invalid_argument(
                "L'intervalle doit etre compris entre 20 et 2000 ms.");
        }
        if (mode != "console" && mode != "gui") {
            throw std::invalid_argument("Le mode doit etre console ou gui.");
        }
        if (infinite && mode == "console") {
            // In console mode the player has no way to stop the simulation
            // cleanly, and one output file is written per generation.
            throw std::invalid_argument(
                "Le mode infini n'est disponible qu'en mode gui.");
        }

        Grid initialGrid = GridFile::load(inputPath);
        const ConwayRule rule;
        Game game(std::move(initialGrid), rule);

        if (mode == "console") {
            ConsoleView view;
            const std::filesystem::path outputFolder =
                inputPath.stem().string() + "_out";
            std::filesystem::create_directories(outputFolder);

            view.render(game.grid());
            for (std::size_t i = 1; i <= *maxIterations; ++i) {
                const bool changed = game.step();
                view.render(game.grid());
                const auto outputPath =
                    outputFolder / ("generation_" + std::to_string(i) + ".txt");
                GridFile::save(game.grid(), outputPath);
                if (!changed) {
                    std::cout << "La grille est stable; arret de la simulation.\n";
                    break;
                }
            }
            std::cout << "Resultats enregistres dans "
                      << outputFolder.string() << ".\n";
        } else {
            runGraphical(game, maxIterations, interval);
        }
    } catch (const std::exception& error) {
        std::cerr << "Erreur : " << error.what() << "\n\n";
        printUsage(argv[0]);
        return 2;
    }
    return 0;
}

} // namespace life

#include "life/Application.hpp"

#include "life/ConsoleView.hpp"
#include "life/Game.hpp"
#include "life/GameTests.hpp"
#include "life/GridFile.hpp"
#include "life/Rule.hpp"
#include "life/SfmlView.hpp"

#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>

#include <chrono>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>

namespace life {
namespace {

std::size_t readCount(const char* text, const std::string& name) {
    std::size_t used = 0;
    const long long value = std::stoll(text, &used);
    if (used != std::string(text).size() || value < 0) {
        throw std::invalid_argument(name + " doit etre un entier positif.");
    }
    return static_cast<std::size_t>(value);
}

} // namespace

void Application::printUsage(const char* executable) {
    std::cout
        << "Utilisation :\n"
        << "  " << executable
        << " <fichier-grille> <console|gui> [iterations] [intervalle-ms]\n"
        << "  " << executable << " --test\n\n"
        << "Exemples :\n"
        << "  " << executable << " data/glider.txt console 10\n"
        << "  " << executable << " data/glider.txt gui 500 150\n"
        << "Dans la fenetre : + accelere, - ralentit, Echap ferme.\n";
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
        const std::size_t maxIterations =
            argc >= 4 ? readCount(argv[3], "Le nombre d'iterations") : 1000;
        const std::size_t intervalValue =
            argc >= 5 ? readCount(argv[4], "L'intervalle") : 150;
        if (intervalValue < 20 || intervalValue > 2000) {
            throw std::invalid_argument(
                "L'intervalle doit etre compris entre 20 et 2000 ms.");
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
            for (std::size_t i = 1; i <= maxIterations; ++i) {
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
        } else if (mode == "gui") {
            SfmlView view;
            std::chrono::milliseconds interval(intervalValue);
            sf::Clock clock;
            view.render(game.grid());

            while (view.isOpen() &&
                   game.iteration() < maxIterations &&
                   !game.isStable()) {
                view.processEvents(interval);
                if (!view.isOpen()) {
                    break;
                }

                if (clock.getElapsedTime() >= sf::milliseconds(
                        static_cast<int>(interval.count()))) {
                    game.step();
                    view.render(game.grid());
                    clock.restart();
                }
            }

            // Keep the last frame visible until the user closes the window.
            while (view.isOpen()) {
                view.processEvents(interval);
                std::this_thread::sleep_for(std::chrono::milliseconds(16));
            }
        } else {
            throw std::invalid_argument(
                "Le mode doit etre console ou gui.");
        }
    } catch (const std::exception& error) {
        std::cerr << "Erreur : " << error.what() << "\n\n";
        printUsage(argv[0]);
        return 2;
    }
    return 0;
}

} // namespace life

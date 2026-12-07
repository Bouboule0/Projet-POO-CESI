#pragma once

#include "life/SimulationControl.hpp"
#include "life/View.hpp"

#include <SFML/Graphics.hpp>

#include <cstddef>
#include <string>

namespace life {

class SfmlView final : public View {
public:
    SfmlView(unsigned int width = 900,
             unsigned int height = 700,
             const std::string& title = "Jeu de la vie");

    void render(const Grid& grid) override;

    // Keyboard: + / Up = faster, - / Down = slower, Space = pause,
    // Escape or closing the window = stop.
    void processEvents(SimulationControl& control);

    // Shows the generation, the speed and the mode in the window title.
    void showStatus(std::size_t generation,
                    const SimulationControl& control,
                    bool infinite,
                    bool finished);

    [[nodiscard]] bool isOpen() const;

private:
    sf::RenderWindow window_;
    std::string baseTitle_;
    std::string currentTitle_;
};

} // namespace life

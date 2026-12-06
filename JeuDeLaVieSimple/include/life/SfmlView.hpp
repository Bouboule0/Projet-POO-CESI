#pragma once

#include "life/View.hpp"

#include <SFML/Graphics.hpp>

#include <chrono>
#include <string>

namespace life {

class SfmlView final : public View {
public:
    SfmlView(unsigned int width = 900,
             unsigned int height = 700,
             const std::string& title = "Jeu de la vie");

    void render(const Grid& grid) override;
    void processEvents(std::chrono::milliseconds& interval);
    [[nodiscard]] bool isOpen() const;

private:
    sf::RenderWindow window_;
};

} // namespace life

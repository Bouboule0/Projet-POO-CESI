#include "life/SfmlView.hpp"

#include "life/Grid.hpp"

#include <algorithm>

namespace life {

SfmlView::SfmlView(unsigned int width,
                   unsigned int height,
                   const std::string& title)
    : window_(sf::VideoMode({width, height}), title) {
    window_.setKeyRepeatEnabled(false);
}

void SfmlView::render(const Grid& grid) {
    window_.clear(sf::Color(22, 27, 38));

    const sf::Vector2u windowSize = window_.getSize();
    const float cellWidth =
        static_cast<float>(windowSize.x) / static_cast<float>(grid.columns());
    const float cellHeight =
        static_cast<float>(windowSize.y) / static_cast<float>(grid.rows());
    const float cellSize = std::min(cellWidth, cellHeight);
    const float offsetX =
        (static_cast<float>(windowSize.x) -
         cellSize * static_cast<float>(grid.columns())) / 2.0F;
    const float offsetY =
        (static_cast<float>(windowSize.y) -
         cellSize * static_cast<float>(grid.rows())) / 2.0F;

    sf::RectangleShape cell;
    cell.setSize({std::max(1.0F, cellSize - 1.0F),
                  std::max(1.0F, cellSize - 1.0F)});
    cell.setFillColor(sf::Color(94, 210, 156));

    for (std::size_t row = 0; row < grid.rows(); ++row) {
        for (std::size_t column = 0; column < grid.columns(); ++column) {
            if (!grid.at(row, column).isAlive()) {
                continue;
            }
            cell.setPosition({
                offsetX + static_cast<float>(column) * cellSize,
                offsetY + static_cast<float>(row) * cellSize
            });
            window_.draw(cell);
        }
    }
    window_.display();
}

void SfmlView::processEvents(std::chrono::milliseconds& interval) {
    while (const auto event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window_.close();
            continue;
        }

        const auto* key = event->getIf<sf::Event::KeyPressed>();
        if (key == nullptr) {
            continue;
        }

        if (key->code == sf::Keyboard::Key::Escape) {
            window_.close();
        } else if (key->code == sf::Keyboard::Key::Equal ||
                   key->code == sf::Keyboard::Key::Add) {
            interval = std::max(std::chrono::milliseconds(20),
                                interval - std::chrono::milliseconds(20));
        } else if (key->code == sf::Keyboard::Key::Hyphen ||
                   key->code == sf::Keyboard::Key::Subtract) {
            interval = std::min(std::chrono::milliseconds(2000),
                                interval + std::chrono::milliseconds(20));
        }
    }
}

bool SfmlView::isOpen() const {
    return window_.isOpen();
}

} // namespace life

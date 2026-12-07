#include "life/SfmlView.hpp"

#include "life/Grid.hpp"

#include <algorithm>

namespace life {

SfmlView::SfmlView(unsigned int width,
                   unsigned int height,
                   const std::string& title)
    : window_(sf::VideoMode({width, height}),
              sf::String::fromUtf8(title.begin(), title.end())),
      baseTitle_(title) {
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

void SfmlView::processEvents(SimulationControl& control) {
    while (const auto event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window_.close();
            continue;
        }

        const auto* key = event->getIf<sf::Event::KeyPressed>();
        if (key == nullptr) {
            continue;
        }

        switch (key->code) {
        case sf::Keyboard::Key::Escape:
            window_.close();
            break;
        case sf::Keyboard::Key::Equal:
        case sf::Keyboard::Key::Add:
        case sf::Keyboard::Key::Up:
            control.faster();
            break;
        case sf::Keyboard::Key::Hyphen:
        case sf::Keyboard::Key::Subtract:
        case sf::Keyboard::Key::Down:
            control.slower();
            break;
        case sf::Keyboard::Key::Space:
            control.togglePause();
            break;
        default:
            break;
        }
    }
}

void SfmlView::showStatus(std::size_t generation,
                          const SimulationControl& control,
                          bool infinite,
                          bool finished) {
    std::string title = baseTitle_ + " - génération " +
                        std::to_string(generation) + " - " +
                        std::to_string(control.interval().count()) + " ms";
    if (infinite) {
        title += " - mode infini";
    }
    if (finished) {
        title += " - terminé (Échap pour quitter)";
    } else if (control.isPaused()) {
        title += " - PAUSE";
    }

    // Changing the title on every frame is useless; only do it when needed.
    if (title != currentTitle_) {
        currentTitle_ = title;
        window_.setTitle(sf::String::fromUtf8(title.begin(), title.end()));
    }
}

bool SfmlView::isOpen() const {
    return window_.isOpen();
}

} // namespace life

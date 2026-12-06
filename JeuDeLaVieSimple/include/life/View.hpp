#pragma once

namespace life {

class Grid;

// Common interface used by both console and graphical display.
class View {
public:
    virtual ~View() = default;
    virtual void render(const Grid& grid) = 0;
};

} // namespace life

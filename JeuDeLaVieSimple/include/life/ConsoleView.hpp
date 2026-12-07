#pragma once

#include "life/View.hpp"

#include <iostream>
#include <ostream>

namespace life {

class ConsoleView final : public View {
public:
    explicit ConsoleView(std::ostream& output = std::cout)
        : output_(output) {}

    void render(const Grid& grid) override;

private:
    std::ostream& output_;
};

} // namespace life

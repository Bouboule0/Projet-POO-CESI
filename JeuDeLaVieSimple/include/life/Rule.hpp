#pragma once

#include <cstddef>

namespace life {

// Independent rule hierarchy: another rule can be added without changing Grid.
class Rule {
public:
    virtual ~Rule() = default;

    [[nodiscard]] virtual bool nextAlive(bool currentlyAlive,
                                         std::size_t aliveNeighbors) const = 0;
};

class ConwayRule final : public Rule {
public:
    [[nodiscard]] bool nextAlive(bool currentlyAlive,
                                 std::size_t aliveNeighbors) const override {
        if (currentlyAlive) {
            return aliveNeighbors == 2 || aliveNeighbors == 3;
        }
        return aliveNeighbors == 3;
    }
};

} // namespace life

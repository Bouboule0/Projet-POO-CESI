#pragma once

#include <memory>

namespace life {

// Base class for the two possible states of a cell.
class CellState {
public:
    virtual ~CellState() = default;
    [[nodiscard]] virtual bool isAlive() const = 0;
};

class AliveState final : public CellState {
public:
    [[nodiscard]] bool isAlive() const override { return true; }

    [[nodiscard]] static std::shared_ptr<const CellState> instance() {
        static const auto state = std::make_shared<const AliveState>();
        return state;
    }
};

class DeadState final : public CellState {
public:
    [[nodiscard]] bool isAlive() const override { return false; }

    [[nodiscard]] static std::shared_ptr<const CellState> instance() {
        static const auto state = std::make_shared<const DeadState>();
        return state;
    }
};

// A Cell owns one state object. Its state is private and can only be changed
// through setAlive().
class Cell {
public:
    Cell() : state_(DeadState::instance()) {}

    [[nodiscard]] bool isAlive() const {
        return state_->isAlive();
    }

    void setAlive(bool alive) {
        state_ = alive ? AliveState::instance() : DeadState::instance();
    }

private:
    std::shared_ptr<const CellState> state_;
};

} // namespace life

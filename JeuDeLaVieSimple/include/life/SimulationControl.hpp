#pragma once

#include <algorithm>
#include <chrono>

namespace life {

// Holds what the player can change while the simulation is running:
// the delay between two generations and the pause state.
class SimulationControl {
public:
    static constexpr std::chrono::milliseconds minInterval{20};
    static constexpr std::chrono::milliseconds maxInterval{2000};

    explicit SimulationControl(std::chrono::milliseconds interval)
        : interval_(std::clamp(interval, minInterval, maxInterval)) {}

    [[nodiscard]] std::chrono::milliseconds interval() const {
        return interval_;
    }
    [[nodiscard]] bool isPaused() const { return paused_; }

    // Each press changes the delay by 25 %, so the whole range
    // (20 ms -> 2000 ms) is covered in about twenty presses.
    void faster() {
        interval_ = std::max(minInterval, interval_ * 4 / 5);
    }
    void slower() {
        interval_ = std::min(maxInterval, interval_ * 5 / 4);
    }
    void togglePause() { paused_ = !paused_; }

private:
    std::chrono::milliseconds interval_;
    bool paused_ = false;
};

} // namespace life


#pragma once

#include <chrono>
#include <cstdint>

namespace titan {

class Time final {
public:
    using Clock = std::chrono::steady_clock;

    void reset() noexcept;
    double tick() noexcept;

    double deltaSeconds() const noexcept {
        return deltaSeconds_;
    }

    double totalSeconds() const noexcept {
        return totalSeconds_;
    }

    std::uint64_t frameIndex() const noexcept {
        return frameIndex_;
    }

private:
    Clock::time_point previous_{};
    double deltaSeconds_ = 0.0;
    double totalSeconds_ = 0.0;
    std::uint64_t frameIndex_ = 0;
};

}

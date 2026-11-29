
#include "Core/Time.h"
#include <algorithm>

namespace titan {

void Time::reset() noexcept {
    previous_ = Clock::now();
    deltaSeconds_ = 0.0;
    totalSeconds_ = 0.0;
    frameIndex_ = 0;
}

double Time::tick() noexcept {
    const auto now = Clock::now();

    deltaSeconds_ =
        std::chrono::duration<double>(
            now - previous_
        ).count();

    previous_ = now;

    deltaSeconds_ = std::clamp(
        deltaSeconds_, 0.0, 0.25
    );

    totalSeconds_ += deltaSeconds_;
    ++frameIndex_;

    return deltaSeconds_;
}

}


#pragma once

#include <cstdint>
#include "Core/Time.h"
#include "World/World.h"

namespace titan {

class Engine final {
public:
    bool initialize() noexcept;
    void update(double realDeltaSeconds) noexcept;
    void shutdown() noexcept;

    World& world() noexcept {
        return world_;
    }

    std::uint64_t simulationTick() const noexcept {
        return simulationTick_;
    }

private:
    static constexpr double FixedStep = 1.0 / 60.0;

    World world_;
    double accumulator_ = 0.0;
    std::uint64_t simulationTick_ = 0;
    bool initialized_ = false;
};

}


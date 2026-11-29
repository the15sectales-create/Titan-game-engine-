
#include "Core/Engine.h"
#include <algorithm>

namespace titan {

bool Engine::initialize() noexcept {
    accumulator_ = 0.0;
    simulationTick_ = 0;
    initialized_ = true;

    const Entity player = world_.createEntity();
    world_.setTransform(player, Transform{});

    return true;
}

void Engine::update(double realDeltaSeconds) noexcept {
    if (!initialized_) return;

    accumulator_ += std::clamp(realDeltaSeconds, 0.0, 0.25);

    constexpr int MaxSteps = 8;
    int steps = 0;

    while (accumulator_ >= FixedStep && steps < MaxSteps) {
        world_.fixedUpdate(FixedStep);
        accumulator_ -= FixedStep;
        ++simulationTick_;
        ++steps;
    }

    if (steps == MaxSteps && accumulator_ >= FixedStep)
        accumulator_ = 0.0;
}

void Engine::shutdown() noexcept {
    initialized_ = false;
}

}

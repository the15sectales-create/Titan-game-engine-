
#include "World/World.h"

namespace titan {

Entity World::createEntity() {
    const Entity id = nextEntity_++;

    if (transforms_.size() < id) {
        transforms_.resize(id);
        alive_.resize(id, false);
    }

    alive_[id - 1] = true;

    return id;
}

bool World::setTransform(
    Entity entity,
    const Transform& transform
) {
    if (entity == 0 ||
        entity > alive_.size() ||
        !alive_[entity - 1]) {
        return false;
    }

    transforms_[entity - 1] = transform;

    return true;
}

const Transform* World::getTransform(
    Entity entity
) const noexcept {

    if (entity == 0 ||
        entity > alive_.size() ||
        !alive_[entity - 1]) {
        return nullptr;
    }

    return &transforms_[entity - 1];
}

void World::fixedUpdate(
    double fixedDeltaSeconds
) noexcept {

    // Physics and world simulation
    // will be implemented in future modules.

    (void)fixedDeltaSeconds;
}

}

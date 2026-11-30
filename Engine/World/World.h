
#pragma once

#include <cstdint>
#include <vector>

namespace titan {

using Entity = std::uint32_t;

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct Transform {
    Vec3 position{};
    Vec3 rotationEuler{};
    Vec3 scale{1.0f, 1.0f, 1.0f};
};

class World final {
public:
    Entity createEntity();

    bool setTransform(
        Entity entity,
        const Transform& transform
    );

    const Transform* getTransform(
        Entity entity
    ) const noexcept;

    void fixedUpdate(
        double fixedDeltaSeconds
    ) noexcept;

private:
    std::vector<Transform> transforms_;
    std::vector<bool> alive_;

    Entity nextEntity_ = 1;
};

}

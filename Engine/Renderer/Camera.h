
#pragma once

namespace titan {

struct Vector3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

class Camera {
public:
    Camera();

    void setPosition(const Vector3& position);
    void setRotation(float pitch, float yaw);

    void setPerspective(
        float fieldOfView,
        float aspectRatio,
        float nearPlane,
        float farPlane
    );

    const float* getViewMatrix() const;
    const float* getProjectionMatrix() const;

private:
    Vector3 position_;
    float pitch_ = 0.0f;
    float yaw_ = 0.0f;

    float view_[16]{};
    float projection_[16]{};

    void updateView();
};

}

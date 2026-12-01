
#include "Renderer/Camera.h"

#include <cmath>

namespace titan {

Camera::Camera() {
    position_ = {0.0f, 0.0f, 3.0f};
    updateView();

    setPerspective(
        60.0f,
        16.0f / 9.0f,
        0.1f,
        1000.0f
    );
}

void Camera::setPosition(const Vector3& position) {
    position_ = position;
    updateView();
}

void Camera::setRotation(float pitch, float yaw) {
    pitch_ = pitch;
    yaw_ = yaw;
    updateView();
}

void Camera::setPerspective(
    float fieldOfView,
    float aspectRatio,
    float nearPlane,
    float farPlane
) {
    const float pi = 3.1415926535f;
    const float fov = fieldOfView * pi / 180.0f;

    const float f = 1.0f / std::tan(fov * 0.5f);

    for (int i = 0; i < 16; ++i) {
        projection_[i] = 0.0f;
    }

    if (aspectRatio <= 0.0f ||
        nearPlane <= 0.0f ||
        farPlane <= nearPlane) {
        return;
    }

    projection_[0] = f / aspectRatio;
    projection_[5] = f;
    projection_[10] =
        (farPlane + nearPlane) /
        (nearPlane - farPlane);

    projection_[11] = -1.0f;

    projection_[14] =
        (2.0f * farPlane * nearPlane) /
        (nearPlane - farPlane);
}

void Camera::updateView() {
    const float cp = std::cos(pitch_);
    const float sp = std::sin(pitch_);
    const float cy = std::cos(yaw_);
    const float sy = std::sin(yaw_);

    const Vector3 forward = {
        sy * cp,
        sp,
        -cy * cp
    };

    const Vector3 right = {
        cy,
        0.0f,
        sy
    };

    const Vector3 up = {
        -sy * sp,
        cp,
        cy * sp
    };

    view_[0] = right.x;
    view_[1] = up.x;
    view_[2] = -forward.x;
    view_[3] = 0.0f;

    view_[4] = right.y;
    view_[5] = up.y;
    view_[6] = -forward.y;
    view_[7] = 0.0f;

    view_[8] = right.z;
    view_[9] = up.z;
    view_[10] = -forward.z;
    view_[11] = 0.0f;

    view_[12] =
        -(right.x * position_.x +
          right.y * position_.y +
          right.z * position_.z);

    view_[13] =
        -(up.x * position_.x +
          up.y * position_.y +
          up.z * position_.z);

    view_[14] =
        forward.x * position_.x +
        forward.y * position_.y +
        forward.z * position_.z;

    view_[15] = 1.0f;
}

const float* Camera::getViewMatrix() const {
    return view_;
}

const float* Camera::getProjectionMatrix() const {
    return projection_;
}

}

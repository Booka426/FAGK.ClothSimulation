#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

glm::vec3 Camera::forward() const {
    float cy = glm::radians(yaw);
    float cp = glm::radians(pitch);
    glm::vec3 dir{
        std::cos(cp) * std::cos(cy),
        std::sin(cp),
        std::cos(cp) * std::sin(cy)
    };
    return glm::normalize(dir);
}

glm::vec3 Camera::right() const {
    return glm::normalize(glm::cross(forward(), glm::vec3(0, 1, 0)));
}

glm::vec3 Camera::up() const {
    return glm::normalize(glm::cross(right(), forward()));
}

void Camera::reset() {
    pos = { 0.0f, 0.6f, 2.2f };
    yaw = -90.0f;
    pitch = -10.0f;
    fov = 60.0f;
}

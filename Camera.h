#pragma once
#include <glm/glm.hpp>

class Camera {
public:
    glm::vec3 pos{ 0.0f, 2.6f, 2.6f };
    float yaw = -90.0f;
    float pitch = -10.0f;
    float fov = 60.0f;

    glm::vec3 forward() const;
    glm::vec3 right() const;
    glm::vec3 up() const;

    void reset();
};

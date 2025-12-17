#pragma once
#include "Camera.h"
#include "InputHandler.h"
#include <GLFW/glfw3.h>

class CameraController {
public:
    void update(Camera& cam, InputHandler& input, float dt, bool *raining, float *windSpeed);
    void toggleWireframe(GLFWwindow* window);

private:
    float speed = 1.5f;
    float sensitivity = 0.15f;
    bool wireframe = false;
    int prevFState = GLFW_RELEASE;
};

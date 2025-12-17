#pragma once
#include <GLFW/glfw3.h>

struct MouseDelta {
    double dx = 0.0;
    double dy = 0.0;
    bool active = false;
};

class InputHandler {
public:
    void update(GLFWwindow* window);
    bool isKeyPressed(int key) const;
    MouseDelta getMouseDelta() const;

private:
    double lastX = 0.0, lastY = 0.0;
    bool firstMouse = true;
    MouseDelta mouseDelta{};
};

#include "InputHandler.h"

void InputHandler::update(GLFWwindow* window) {
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
        double x, y;
        glfwGetCursorPos(window, &x, &y);
        if (firstMouse) {
            lastX = x; lastY = y; firstMouse = false;
        }
        mouseDelta.dx = x - lastX;
        mouseDelta.dy = y - lastY;
        mouseDelta.active = true;
        lastX = x; lastY = y;
    }
    else {
        firstMouse = true;
        mouseDelta = {};
    }
}

bool InputHandler::isKeyPressed(int key) const {
    return glfwGetKey(glfwGetCurrentContext(), key) == GLFW_PRESS;
}

MouseDelta InputHandler::getMouseDelta() const { return mouseDelta; }

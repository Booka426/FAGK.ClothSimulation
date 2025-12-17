
#include <glad/glad.h>
#include "CameraController.h"

void CameraController::update(Camera& cam, InputHandler& input, float dt, bool *raining, float* windSpeed) {
    float vel = speed * dt;

    if (input.isKeyPressed(GLFW_KEY_W)) cam.pos += cam.forward() * vel;
    if (input.isKeyPressed(GLFW_KEY_S)) cam.pos -= cam.forward() * vel;
    if (input.isKeyPressed(GLFW_KEY_A)) cam.pos -= cam.right() * vel;
    if (input.isKeyPressed(GLFW_KEY_D)) cam.pos += cam.right() * vel;
    if (input.isKeyPressed(GLFW_KEY_Q)) cam.pos -= cam.up() * vel;
    if (input.isKeyPressed(GLFW_KEY_E)) cam.pos += cam.up() * vel;
    
    if (input.isKeyPressed(GLFW_KEY_T)) {
        (*raining) = !(*raining);
    }

    if (input.isKeyPressed(GLFW_KEY_KP_ADD)) {
        *windSpeed += 1.0f;
    }
    if (input.isKeyPressed(GLFW_KEY_KP_SUBTRACT)) {
        *windSpeed -= 1.0f;
    }
    if (input.isKeyPressed(GLFW_KEY_R)) cam.reset();

    MouseDelta m = input.getMouseDelta();
    if (m.active) {
        cam.yaw += float(m.dx) * sensitivity;
        cam.pitch -= float(m.dy) * sensitivity;
        if (cam.pitch > 89.0f) cam.pitch = 89.0f;
        if (cam.pitch < -89.0f) cam.pitch = -89.0f;
    }
}

void CameraController::toggleWireframe(GLFWwindow* window) {
    int fNow = glfwGetKey(window, GLFW_KEY_F);
    if (fNow == GLFW_PRESS && prevFState == GLFW_RELEASE) {
        wireframe = !wireframe;
        glPolygonMode(GL_FRONT_AND_BACK, wireframe ? GL_LINE : GL_FILL);
    }
    prevFState = fNow;
}



#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include "Camera.h"
#include "Shader.h"
#include "Mesh.h"
#include "InputHandler.h"
#include "CameraController.h"
#include "ClothPhysics.h"
#include <iostream>
#include "Cloth.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "RainSystem.h"

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* window = glfwCreateWindow(1280, 720, "Cloth Demo", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    glEnable(GL_DEPTH_TEST);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");


    Camera cam;
    InputHandler input;
    CameraController controller;
    glm::vec3 lightDir = glm::vec3(1.0f, 1.0f, 0.0f);

    Cloth cloth;
    cloth.createCloth(100, 20);
    cloth.clothPhysics.setPinnedTopOnBar(/*y=*/0.0f, /*xLeft=*/-1.2f * 0.5f, /*xRight=*/1.2f * 0.5f);
    /*for (int i = 20; i < 80; i += 5)
    {
        for (int j = 0; j < 4; j++)
        {
            cloth.clothPhysics.pinNode(j+i, 0);
        }
    }*/
    
    cloth.translateCloth(glm::vec3(0.0f, 2.0f, 1.0f));

    glm::vec3 windDir = glm::normalize(glm::vec3(1.0f, 0.0f, 0.3f));
    float windSpeed = 25.0f;
    bool raining = false;

    RainSystem rain;
    rain.init(400);

    double lastTime = glfwGetTime();
    float t = 0.f;
    int winW, winH;
    glfwGetFramebufferSize(window, &winW, &winH);
    
    ///////////////////////////////////////////////////////////////////////////////////////////////////

    while (!glfwWindowShouldClose(window)) {
        double now = glfwGetTime();
        float dt = float(now - lastTime);
        lastTime = now; t += dt;

        glfwPollEvents();
        input.update(window);
        controller.update(cam, input, dt, &raining, &windSpeed);
        controller.toggleWireframe(window);

        // === Phisics ===

        cloth.clothPhysics.setRaining(raining);
        cloth.simulate(1.0f / 60.0f, windDir, windSpeed);
        rain.update(dt, raining);


        // === HUD (ImGui) ===

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Cloth simulation");

        ImGui::Checkbox("Rain", &raining);

        ImGui::SliderFloat("Wind speed", &windSpeed, 0.0f, 40.0f);

        static float windX = 1.0f;
        static float windY = 0.0f;
        static float windZ = 0.3f;
        ImGui::SliderFloat("Wind X", &windX, -1.0f, 1.0f);
        ImGui::SliderFloat("Wind Y", &windY, -1.0f, 1.0f);
        ImGui::SliderFloat("Wind Z", &windZ, -1.0f, 1.0f);
        windDir = glm::normalize(glm::vec3(windX, windY, windZ));

        ImGui::Text("Normilize Wind Direction:\n X:%.2f, Y:%.2f, Z:%.2f", windDir.x, windDir.y, windDir.z);

        ImGui::Text("Humidity: %.2f", cloth.clothPhysics.humidity);


        ImGui::End();

        // === Render ===

        glClearColor(0.18f, 0.22f, 0.27f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 proj = glm::perspective(glm::radians(cam.fov), (float)winW / winH, 0.05f, 100.0f);
        glm::mat4 view = glm::lookAt(cam.pos, cam.pos + cam.forward(), glm::vec3(0, 1, 0));
        glm::mat4 model(1.0f);
        glm::mat4 mvp = proj * view * model;

        cloth.shader(mvp, model, cam.pos, lightDir);
        cloth.draw();
        if (raining)
        {
            glm::mat4 vp = proj * view;
            rain.draw(vp);
        }

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwTerminate();
    return 0;
}

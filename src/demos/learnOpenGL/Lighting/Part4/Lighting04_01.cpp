// Copyright (c) 2024 C.R. Drisko. All rights reserved.
// Licensed under the MIT License. See the LICENSE file in the project root for more information.
//
// Name: Lighting04_01.cpp
// Author: crdrisko
// Date: 05/09/2025-05:49:21
// Description:

#include <cmath>
#include <map>
#include <memory>
#include <string>

#include <dryphys/dryphys.hpp>
#include <partitionEngine/partitionEngine.hpp>

#include "learnOpenGL/learnOpenGL.hpp"

using namespace PartitionEngine;

void processInput(Window& window, Camera& camera);

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        std::cout << "Usage: " << argv[0] << " <config_file>\n";
        return EXIT_FAILURE;
    }

    Window window {800, 600, "Lighting: Lighting Maps Diffuse Map"};

    glfwSetInputMode(window.window(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    Camera camera {DryPhys::Vector3D {0, 0, 3}};

    Assets assets {};
    assets.loadFromFile(argv[1]);

    const DryPhys::Transform4D ident {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};

    ShaderProgram* lightingShader     = assets.getShaderProgram("Lighting3_1");
    ShaderProgram* lightingCubeShader = assets.getShaderProgram("Lighting1_1b");

    auto meshes = parseMeshFile("cube.mesh");

    DryPhys::Vector3D lightPos {1.2, 1.0, 2.0};

    while (window.isOpen())
    {
        window.pollEvents();
        processInput(window, camera);

        window.clear(ColorRGBA {25, 25, 25, 255});

        const auto& [speed, fov, sensitivity, up] = camera.config();

        lightingShader->use();
        lightingShader->setUniform("material.ambient", 1.0f, 0.5f, 0.31f);
        lightingShader->setUniform("material.diffuse", 1.0f, 0.5f, 0.31f);
        lightingShader->setUniform("material.specular", 0.5f, 0.5f, 0.5f);
        lightingShader->setUniform("material.shininess", 32.0f);

        DryPhys::Vector3D lightColor;
        lightColor.x = std::sin(glfwGetTime() * 2.0);
        lightColor.y = std::sin(glfwGetTime() * 0.7);
        lightColor.z = std::sin(glfwGetTime() * 1.3);

        DryPhys::Vector3D diffuseColor = lightColor * 0.5;
        DryPhys::Vector3D ambientColor = diffuseColor * 0.2f;

        lightingShader->setUniform("light.position", 1.2f, 1.0f, 2.0f);
        lightingShader->setUniformVector("light.ambient", ambientColor);
        lightingShader->setUniformVector("light.diffuse", diffuseColor);
        lightingShader->setUniform("light.specular", 1.0f, 1.0f, 1.0f);

        auto viewPosition = camera.position();

        lightingShader->setUniform("viewPos",
            static_cast<float>(viewPosition.x),
            static_cast<float>(viewPosition.y),
            static_cast<float>(viewPosition.z));

        lightingShader->setUniformMatrix("view", camera.getView());
        lightingShader->setUniformMatrix("projection", makeProjection(DryPhys::radians(fov), 800.0 / 600.0, 0.1, 100.0));
        lightingShader->setUniformMatrix("model", ident);

        meshes["Cube"]->draw();

        lightingCubeShader->use();
        lightingCubeShader->setUniformMatrix("view", camera.getView());
        lightingCubeShader->setUniformMatrix("projection", makeProjection(DryPhys::radians(fov), 800.0 / 600.0, 0.1, 100.0));

        DryPhys::Transform4D model {ident};
        model = model * translate(lightPos);
        model = model * scale(0.2);
        lightingCubeShader->setUniformMatrix("model", model);

        meshes["Cube"]->draw();

        window.display();
    }
}

void processInput(Window& window, Camera& camera)
{
    GLFWwindow* win = window.window();

    if (glfwGetKey(win, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(win, true);

    static bool firstMouse     = true;
    static DryPhys::real lastX = 800.0 / 2.0;
    static DryPhys::real lastY = 600.0 / 2.0;

    static double deltaTime {};
    static double lastFrame {};

    double currentFrame = glfwGetTime();
    deltaTime           = currentFrame - lastFrame;
    lastFrame           = currentFrame;

    if (glfwGetKey(win, GLFW_KEY_W) == GLFW_PRESS)
        camera.processMovement(Camera::FORWARD, deltaTime);

    if (glfwGetKey(win, GLFW_KEY_S) == GLFW_PRESS)
        camera.processMovement(Camera::BACKWARD, deltaTime);

    if (glfwGetKey(win, GLFW_KEY_A) == GLFW_PRESS)
        camera.processMovement(Camera::LEFT, deltaTime);

    if (glfwGetKey(win, GLFW_KEY_D) == GLFW_PRESS)
        camera.processMovement(Camera::RIGHT, deltaTime);

    auto& events = window.getEvents();

    while (!events.empty())
    {
        auto& event = events.front();

        if (auto* closeEvent = event.getEvent<Event::Closed>())
        {
            glfwSetWindowShouldClose(win, true);
        }

        if (auto* mouseEvent = event.getEvent<Event::MouseMoved>())
        {
            if (firstMouse)
            {
                lastX      = mouseEvent->xpos;
                lastY      = mouseEvent->ypos;
                firstMouse = false;
            }

            DryPhys::real xoffset = mouseEvent->xpos - lastX;
            DryPhys::real yoffset = lastY - mouseEvent->ypos;
            lastX                 = mouseEvent->xpos;
            lastY                 = mouseEvent->ypos;

            camera.processMouseMovement(xoffset, yoffset);
        }

        if (auto* scrollEvent = event.getEvent<Event::Scroll>())
        {
            camera.processMouseScroll(scrollEvent->y);
        }

        events.pop();
    }
}

// Copyright (c) 2024 C.R. Drisko. All rights reserved.
// Licensed under the MIT License. See the LICENSE file in the project root for more information.
//
// Name: engine.cpp
// Author: crdrisko
// Date: 01/12/2025-08:58:28
// Description:

#include "partitionEngine/engine/engine.hpp"

#include <chrono>
#include <iostream>
#include <memory>
#include <string>

#include "partitionEngine/engine/action.hpp"
#include "partitionEngine/engine/scene.hpp"

namespace PartitionEngine
{
    Engine::Engine(int width, int height, const std::string& title, const std::string& assets)
    {
        window_.create(width, height, title);

        init(assets);
    }

    void Engine::init(const std::string& assets) { assets_.loadFromFile(assets); }

    void Engine::update()
    {
        if (sceneMap_.empty())
        {
            std::cerr << "No scene set - try calling setDefaultScene() before run().\n";
            quit();
            return;
        }

        processInput();
        currentScene()->simulate(simulationSpeed_);
        currentScene()->render();

        window_.display();
    }

    void Engine::processInput()
    {
        window_.pollEvents();

        // glfwSetKeyCallback(window_, )

        // GLFW_PRESS, GLFW_REPEAT, GLFW_RELEASE

        // for (auto event : window_.events_)
        // {
        //     try
        //     {
        //         camera.ProcessMouseScroll(event.getEvent<Event::Scroll>().y);
        //     }
        //     catch (const std::exception& e)
        //     {
        //         std::cerr << e.what() << '\n';
        //     }
        // }

        if (glfwGetKey(window_.window(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
            quit();

        if (glfwGetKey(window_.window(), GLFW_KEY_W) == GLFW_PRESS)
            camera.position() += camera.front() * camera.config().speed;

        if (glfwGetKey(window_.window(), GLFW_KEY_S) == GLFW_PRESS)
            camera.position() -= camera.front() * camera.config().speed;

        if (glfwGetKey(window_.window(), GLFW_KEY_A) == GLFW_PRESS)
        {
            DryPhys::Vector3D val = (camera.front()).cross(camera.up());
            val.normalize();

            camera.position() -= val * camera.config().speed;
        }

        if (glfwGetKey(window_.window(), GLFW_KEY_D) == GLFW_PRESS)
        {
            DryPhys::Vector3D val = (camera.front()).cross(camera.up());
            val.normalize();

            camera.position() += val * camera.config().speed;
        }

        // sf::Event event;
        // while (window_.pollEvent(event))
        // {
        //     if (event.type == sf::Event::Closed)
        //     {
        //         quit();
        //     }

        //     if (event.type == sf::Event::KeyPressed || event.type == sf::Event::KeyReleased)
        //     {
        //         // If the current scene does not have an action associated with this key, skip the event
        //         if (currentScene()->getActionMap().find(event.key.code) == currentScene()->getActionMap().end())
        //         {
        //             continue;
        //         }

        //         const Action::Types actionType = (event.type == sf::Event::KeyPressed) ? Action::START : Action::END;

        //         currentScene()->doAction(Action(currentScene()->getActionMap().at(event.key.code), actionType));
        //     }

        //     auto mousePos = sf::Mouse::getPosition(window_);
        //     DryPhys::Vector3D mpos {static_cast<float>(mousePos.x), static_cast<float>(mousePos.y), 0};

        //     if (event.type == sf::Event::MouseButtonPressed)
        //     {
        //         switch (event.mouseButton.button)
        //         {
        //         case sf::Mouse::Left:
        //         {
        //             currentScene()->doAction(Action {"LEFT_CLICK", Action::START, mpos});
        //             break;
        //         }
        //         case sf::Mouse::Middle:
        //         {
        //             currentScene()->doAction(Action {"MIDDLE_CLICK", Action::START, mpos});
        //             break;
        //         }
        //         case sf::Mouse::Right:
        //         {
        //             currentScene()->doAction(Action {"RIGHT_CLICK", Action::START, mpos});
        //             break;
        //         }
        //         default:
        //             break;
        //         }
        //     }

        //     if (event.type == sf::Event::MouseButtonReleased)
        //     {
        //         switch (event.mouseButton.button)
        //         {
        //         case sf::Mouse::Left:
        //         {
        //             currentScene()->doAction(Action {"LEFT_CLICK", Action::END, mpos});
        //             break;
        //         }
        //         case sf::Mouse::Middle:
        //         {
        //             currentScene()->doAction(Action {"MIDDLE_CLICK", Action::END, mpos});
        //             break;
        //         }
        //         case sf::Mouse::Right:
        //         {
        //             currentScene()->doAction(Action {"RIGHT_CLICK", Action::END, mpos});
        //             break;
        //         }
        //         default:
        //             break;
        //         }
        //     }

        //     if (event.type == sf::Event::MouseMoved)
        //     {
        //         DryPhys::Vector3D mouseMoved {
        //             static_cast<float>(event.mouseMove.x), static_cast<float>(event.mouseMove.y), 0};

        //         currentScene()->doAction(Action {"MOUSE_MOVE", Action::START, mouseMoved});
        //     }
        // }
    }

    void Engine::changeScene(const std::string& sceneName, std::shared_ptr<Scene> scene, bool endCurrentScene)
    {
        if (endCurrentScene)
        {
            if (auto it = sceneMap_.find(currentScene_); it != sceneMap_.end())
                sceneMap_.erase(it);
        }

        if (sceneMap_.find(sceneName) == sceneMap_.end())
        {
            sceneMap_[sceneName] = scene;
        }

        currentScene_ = sceneName;
    }

    double calcAverageTick(int newTick)
    {
        static int tickindex {};
        static double ticksum {};
        static int ticklist[100] {};

        ticksum -= ticklist[tickindex];
        ticksum += newTick;
        ticklist[tickindex++] = newTick;
        tickindex %= 100;

        return (ticksum / 100);
    }

    void Engine::run()
    {
        auto previous = std::chrono::high_resolution_clock::now();
        int count {};

        while (isRunning())
        {
            auto current = std::chrono::high_resolution_clock::now();
            auto elapsed = current - previous;
            auto convert = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count();

            camera.config().speed = 2.5 * convert / 1000;

            previous = current;
            simulationSpeed_ += convert;

            update();

            if (double val = calcAverageTick(1000.0 / convert); count++ % 100 == 0 && convert != 0)
                fps_ = val;
        }
    }

    void Engine::quit() { running_ = false; }
}   // namespace PartitionEngine

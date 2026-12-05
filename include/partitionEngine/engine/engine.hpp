// Copyright (c) 2024 C.R. Drisko. All rights reserved.
// Licensed under the MIT License. See the LICENSE file in the project root for more information.
//
// Name: engine.hpp
// Author: crdrisko
// Date: 01/12/2025-08:52:14
// Description:

#ifndef DRYPHYS_INCLUDE_ENGINE3D_ENGINE_HPP
#define DRYPHYS_INCLUDE_ENGINE3D_ENGINE_HPP

#include <map>
#include <memory>
#include <string>

#include "partitionEngine/engine/assets.hpp"
#include "partitionEngine/engine/camera.hpp"
#include "partitionEngine/engine/scene.hpp"
#include "partitionEngine/window/window.hpp"

namespace PartitionEngine
{
    class Engine
    {
        using SceneMap = std::map<std::string, std::shared_ptr<Scene>>;

    private:
        Window window_;
        Assets assets_;
        std::string currentScene_;
        SceneMap sceneMap_;
        long long simulationSpeed_ {};
        double fps_ {};

    public:
        Camera camera;

        bool running_ {true};

        void init(const std::string& assets);
        void update();
        void processInput();

        std::shared_ptr<Scene> currentScene() { return sceneMap_[currentScene_]; }

    public:
        Engine(int width, int height, const std::string& title, const std::string& assets);

        template<typename T, typename... TArgs>
        void setDefaultScene(const std::string& sceneName, TArgs... args)
        {
            changeScene(sceneName, std::make_shared<T>(this, args...));
        }

        void changeScene(const std::string& sceneName, std::shared_ptr<Scene> scene, bool endCurrentScene = true);

        void run();
        void quit();
        double getFPS() const { return fps_; }

        Window& window() { return window_; }
        Assets& assets() { return assets_; }
        bool isRunning() { return running_ && window_.isOpen(); }
    };
}   // namespace PartitionEngine

#endif

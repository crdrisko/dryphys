// Copyright (c) 2024 C.R. Drisko. All rights reserved.
// Licensed under the MIT License. See the LICENSE file in the project root for more information.
//
// Name: scene.hpp
// Author: crdrisko
// Date: 01/12/2025-09:12:40
// Description:

#ifndef DRYPHYS_INCLUDE_ENGINE3D_SCENE_HPP
#define DRYPHYS_INCLUDE_ENGINE3D_SCENE_HPP

#include <cstddef>
#include <map>
#include <string>

#include <dryphys/dryphys.hpp>

#include "partitionEngine/engine/forwardDeclare.hpp"

namespace PartitionEngine
{
    class Scene
    {
        using ActionMap = std::map<int, std::string>;

    protected:
        Engine* engine_ {};
        std::size_t currentFrame_ {};
        ActionMap actionMap_;
        bool paused_ {};

        void setPaused(bool paused) { paused_ = paused; }

        virtual void preUpdate() {}
        virtual void postUpdate() {}

        virtual void update()                           = 0;
        virtual void doActionImpl(const Action& action) = 0;
        virtual void onEnd()                            = 0;

        void registerAction(int inputKeyCode, const std::string& actionName);

    public:
        Scene() = default;
        explicit Scene(Engine* engine) : engine_ {engine} {}
        virtual ~Scene() = default;

        void doAction(const Action& action);
        void simulate(long long& lag);
        virtual void render() = 0;

        std::size_t currentFrame() const { return currentFrame_; }
        const ActionMap& getActionMap() const { return actionMap_; }
    };
}   // namespace PartitionEngine

#endif

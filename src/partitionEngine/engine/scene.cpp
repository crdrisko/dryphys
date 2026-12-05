// Copyright (c) 2024 C.R. Drisko. All rights reserved.
// Licensed under the MIT License. See the LICENSE file in the project root for more information.
//
// Name: scene.cpp
// Author: crdrisko
// Date: 01/12/2025-09:16:48
// Description:

#include "partitionEngine/engine/scene.hpp"

#include <cstddef>
#include <string>

#include <dryphys/dryphys.hpp>

#include "partitionEngine/engine/action.hpp"
#include "partitionEngine/engine/engine.hpp"

namespace PartitionEngine
{
    void Scene::doAction(const Action& action) { doActionImpl(action); }

    void Scene::simulate(long long& lag)
    {
        static double ms_per_update = 1000.0 / 240.0;

        preUpdate();

        while (lag >= ms_per_update)
        {
            update();
            lag -= ms_per_update;
        }

        postUpdate();
    }

    void Scene::registerAction(int inputKeyCode, const std::string& actionName) { actionMap_[inputKeyCode] = actionName; }
}   // namespace PartitionEngine

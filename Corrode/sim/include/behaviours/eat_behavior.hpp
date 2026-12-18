/*
    Project Corrode Simulation Engine
    eat_behavior.hpp - Have an entity just walk around
*/
#pragma once

#include <behavior.hpp>
#include <simulation_config.hpp>

namespace Simulation{
    class EatBehavior : public Behavior {
        EatBehaviorConfig config_;

    public:
        explicit EatBehavior(const EatBehaviorConfig& config = {});

        // Execute this behavior
        void execute(Entity* entity, World* world) override;
    };
}

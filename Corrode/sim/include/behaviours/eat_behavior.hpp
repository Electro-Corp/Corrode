/*
    Project Corrode Simulation Engine
    eat_behavior.hpp - Graze on the current terrain cell
*/
#pragma once

#include <behavior.hpp>
#include <simulation_config.hpp>

namespace Simulation{
    class EatBehavior : public Behavior {
        EatBehaviorConfig config_;

    public:
        explicit EatBehavior(const EatBehaviorConfig& config = {});

        void updateWeight(Entity* entity, World* world, float vegetationWeight);
        void execute(Entity* entity, World* world) override;
    };
}

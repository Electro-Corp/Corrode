/*
    Project Corrode Simulation Engine
    roam_behavior.hpp - Have an entity just walk around
*/
#pragma once

#include <behavior.hpp>
#include <simulation_config.hpp>

namespace Simulation{
    class RoamBehavior : public Behavior {
        double acceleration_;

    public:
        explicit RoamBehavior(double acceleration = BasicEntityConfig{}.roamAcceleration);

        // Execute this behavior
        void execute(Entity* entity, World* world) override;
    };
}

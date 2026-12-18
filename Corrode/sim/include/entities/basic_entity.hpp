/*
    Project Corrode Simulation Engine
    basic_entity.hpp - Basic implementation of the entity
*/
#pragma once

// Sim
#include <entity.hpp>
#include <simulation_config.hpp>
// Behaviors
#include <behaviours/roam_behavior.hpp>
#include <behaviours/find_food_behavior.hpp>
#include <behaviours/eat_behavior.hpp>

// Common
#include <common/log.hpp>

namespace Simulation {
    enum Stats {
        HUNGER,
        THIRST,
        HAPPINESS,
        FEAR,
        ANGER,
        SEXUAL
    };

    class BasicEntity : public Entity {
    private:
        BasicEntityConfig config_;

        // To move our jit
        double xOff, zOff, targetX, targetZ;
        // One time variables
        bool dead, outOfWater;
        bool ateThisTick_ = false;

        // His... desires!
        RoamBehavior roam;
        FindFoodBehavior findFood;
        EatBehavior eat;

        // Used for quickly figuring out what the highest weight is
        std::vector<Behavior*> behaviors;

        // Update stats
        void updateStats(World* world);
    public:
        explicit BasicEntity(const BasicEntityConfig& config = {});

        bool isDead() const { return dead; }
        bool isHungry() const { return stats[HUNGER] > statLimits[HUNGER]; }
        bool ateThisTick() const { return ateThisTick_; }

        void tick(World* world) override;
        
        void move(double dx, double dy, World* world) override;
        void stop() override;
    };
} // SIMULATION

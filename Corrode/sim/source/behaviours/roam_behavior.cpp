/*
    Project Corrode Simulation Engine
    roam_behavior.cpp - Roam around 
*/

#include <behaviours/roam_behavior.hpp>

#include <cstdlib>

namespace Simulation{

RoamBehavior::RoamBehavior(double acceleration) : acceleration_(acceleration) {}

// Execute this behavior
void RoamBehavior::execute(Entity* entity, World* world){
    const auto randomAcceleration = [this]() {
        return (std::rand() / static_cast<double>(RAND_MAX) * 2.0 - 1.0) * acceleration_;
    };
    const double dX = randomAcceleration();
    const double dY = randomAcceleration();

    entity->move(dX * world->delta, dY * world->delta, world);
}

} // SIMUlATION

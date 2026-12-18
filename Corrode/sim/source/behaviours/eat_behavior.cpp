/*
    Project Corrode Simulation Engine
    eat_behavior.cpp - Roam around 
*/

#include <behaviours/eat_behavior.hpp>
// Basic entity
#include <entities/basic_entity.hpp>

namespace Simulation{

EatBehavior::EatBehavior(const EatBehaviorConfig& config) : config_(config) {
    priority = config_.normalPriority;
}

// Execute this behavior
void EatBehavior::execute(Entity* entity, World* world){
    entity->stats[HUNGER] -= entity->statMods[HUNGER] * config_.hungerRelief;
    const auto position = entity->transform.getPosition();
    auto& cell = world->terrain->cellAt(position.x, position.z);
    cell.vegetation.amount -= entity->statMods[HUNGER] * config_.vegetationConsumptionRate * world->delta;

    if(entity->stats[HUNGER] > entity->statLimits[HUNGER]){
        priority = config_.hungryPriority;
        entity->stop();
    }else{
        priority = config_.normalPriority;
    }
}

} // SIMUlATION

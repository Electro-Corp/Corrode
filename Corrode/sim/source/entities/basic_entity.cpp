/*
    Project Corrode Simulation Engine
    basic_entity.cpp - Basic implementation of the entity
*/
#include <entities/basic_entity.hpp>

#include <algorithm>
#include <cstdlib>

namespace Simulation {

BasicEntity::BasicEntity(const BasicEntityConfig& config)
    : config_(config), roam(config.roamAcceleration), eat(config.eating) {
    // Setup offsets
    this->xOff = 0.0;
    this->zOff = 0.0;
    // A range of zero disables variation.
    const int modifierRange = std::max(1, config.hungerModifierRange);
    const int limitRange = std::max(1, config.limitVariationRange);
    const long long hungerRoll = std::rand() % modifierRange;
    statMods[HUNGER] = (hungerRoll * std::rand()) % modifierRange;
    statMods[THIRST] = config.thirstModifier;
    // Setup limits
    statLimits[HUNGER] = config.hungerLimitBase + (std::rand() % limitRange);
    statLimits[THIRST] = config.thirstLimitBase + (std::rand() % limitRange);
    // Setup stats
    stats[HUNGER] = config.initialHunger;
    stats[THIRST] = config.initialThirst;
    stats[SEXUAL] = config.initialSexDrive;
    stats[FEAR] = config.initialFear;
    // One time things
    this->dead = false;
    this->outOfWater = false;
    // Add all the behaviors
    behaviors.push_back(&roam);
    behaviors.push_back(&findFood);
    behaviors.push_back(&eat);
}

void BasicEntity::tick(World* world){
    if(!dead){
        // Update stats
        updateStats(world);
        // Find the highest weighted thing
        double hBehaviorW = 0.0; // Save the highest weight so we dont need to make unnnessary calls to vector[id]
        int id = 0; 
        for(int i = 0; i < behaviors.size(); i++){
            if((behaviors[i]->weight * behaviors[i]->priority) > hBehaviorW){
                hBehaviorW = behaviors[i]->weight * behaviors[i]->priority;
                id = i;
            }
        }
        // Exeucte the highest weighted action
        behaviors[id]->execute(this, world);
    }else{
        // Bob up and down so we know you dead
        this->transform.setPosition(glm::vec3(
            this->transform.getPosition().x,
            this->transform.getPosition().y + config_.deathBobAmplitude * sin(statMods[HUNGER]),
            this->transform.getPosition().z
        ));
    }
}

void BasicEntity::move(double dx, double dy, World* world){
    xOff += dx;
    zOff += dy;
    // Calculate movement    
    const float nextX = this->transform.getPosition().x + static_cast<float>(xOff);
    const float nextZ = this->transform.getPosition().z + static_cast<float>(zOff);
    std::size_t cellX = 0;
    std::size_t cellZ = 0;

    // Is it a valid cell
    if(!world->terrain->cellCoordinatesAt(nextX, nextZ, cellX, cellZ)) {
        zOff *= -1;
        xOff *= -1;
        return;
    }

    // Is it water?
    if((world->terrain->belowWaterAt(nextX, nextZ))){
        // Let jits escape the water
        if(outOfWater) {
            xOff *= -1;
            zOff *= -1;
            return;
        }
    }else{
        outOfWater = true;
    }

    // Move
    // Snap to the ground
    this->transform.setPosition(glm::vec3(
        nextX,
        world->terrain->surfaceHeightAt(cellX, cellZ) + config_.groundOffset,
        nextZ
    ));
}

void BasicEntity::stop(){
    zOff = 0;
    xOff = 0;
}

void BasicEntity::updateStats(World* world){
    const double movementPenalty = 1.0 + (xOff * xOff + zOff * zOff) * config_.movementPenaltyScale;
    // Update all stats
    stats[HUNGER] += statMods[HUNGER] * world->delta * movementPenalty * config_.hungerRate;
    stats[THIRST] += statMods[THIRST] * world->delta;
    stats[HAPPINESS] = config_.maxHappiness - (stats[HUNGER] * config_.hungerHappinessPenalty
                                               + stats[THIRST] * config_.thirstHappinessPenalty);

    // Check if we're dead
    if(stats[HUNGER] > config_.lethalHunger || stats[THIRST] > config_.lethalThirst){
        this->dead = true;
    }

    // Update weights
    roam.weight = (stats[HAPPINESS] + stats[SEXUAL]) / (stats[FEAR] + config_.roamFearOffset);
    findFood.weight = stats[HUNGER] / stats[HAPPINESS];
    const auto& cell = world->terrain->cellAt(transform.getPosition().x, transform.getPosition().z);
    eat.weight = cell.vegetation.amount * config_.vegetationWeight + stats[HUNGER];

    // LOG("BasicEntity::updateStats", std::string{
    //     "roam[" + std::to_string(roam.weight) + "], "
    //     + "findFood[" + std::to_string(findFood.weight) + "], "
    //     + "eat[" + std::to_string(eat.weight) + "]"
    // });
}

} // SIMULATION

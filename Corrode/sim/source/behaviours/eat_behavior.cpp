/*
    Project Corrode Simulation Engine
    eat_behavior.cpp - Graze on the current terrain cell
*/

#include <behaviours/eat_behavior.hpp>
#include <entities/basic_entity.hpp>
#include <algorithm>
#include <cmath>

namespace Simulation{

namespace {

TerrainCell* grazingCell(Entity* entity, World* world) {
    if (!world->terrain || entity->stats[HUNGER] <= 0.0 || entity->statMods[HUNGER] <= 0.0) {
        return nullptr;
    }
    const auto position = entity->transform.getPosition();
    std::size_t x, z;
    if (!world->terrain->cellCoordinatesAt(position.x, position.z, x, z)) {
        return nullptr;
    }
    auto& cell = world->terrain->cellAt(x, z);
    return !cell.water.belowWater && cell.vegetation.amount > 0.0f ? &cell : nullptr;
}

} // namespace

EatBehavior::EatBehavior(const EatBehaviorConfig& config) : config_(config) {
    priority = config_.normalPriority;
}

void EatBehavior::updateWeight(Entity* entity, World* world, float vegetationWeight) {
    const auto* cell = grazingCell(entity, world);
    if (!cell) {
        weight = 0.0;
        priority = config_.normalPriority;
        return;
    }
    weight = cell->vegetation.amount * vegetationWeight + entity->stats[HUNGER];
}

void EatBehavior::execute(Entity* entity, World* world) {
    priority = config_.normalPriority;
    auto* cell = grazingCell(entity, world);
    if (!cell || !std::isfinite(world->delta) || world->delta <= 0.0 ||
        config_.vegetationConsumptionRate <= 0.0 || config_.hungerReliefPerVegetation <= 0.0) {
        return;
    }

    auto& hunger = entity->stats[HUNGER];
    auto& amount = cell->vegetation.amount;
    const double requested = entity->statMods[HUNGER] * config_.vegetationConsumptionRate * world->delta;
    const double needed = hunger / config_.hungerReliefPerVegetation;
    const double available = amount;
    amount = static_cast<float>(available - std::min({requested, needed, available}));
    const double eaten = available - amount;
    hunger = std::max(0.0, hunger - eaten * config_.hungerReliefPerVegetation);

    if (amount > 0.0f && hunger > entity->statLimits[HUNGER]) {
        priority = config_.hungryPriority;
        entity->stop();
    }
}

} // SIMUlATION

#pragma once

#include <terrain_generator.hpp>

namespace Simulation {

struct VegetationConfig {
    float initialFertilityFraction = 0.65f;
    double regrowthRate = 0.10; // Recover half the missing vegetation in about 7 seconds.
};

struct EatBehaviorConfig {
    double hungerReliefPerVegetation = 10.0; // Hunger points per unit actually eaten.
    double vegetationConsumptionRate = 1.2;  // Units per second per hunger modifier.
    // Below 0.5, roaming beats eating on bare ground up to the default lethal hunger.
    double normalPriority = 0.35;
    double hungryPriority = 0.45;
};

struct BasicEntityConfig {
    double initialHunger = 25.0;
    double initialThirst = 0.0;
    double initialSexDrive = 0.0;
    double initialFear = 0.0;

    // Random modifiers and limit offsets start at zero and exclude the upper bound.
    int hungerModifierRange = 7;
    double thirstModifier = 0.0;
    int hungerLimitBase = 30;
    int thirstLimitBase = 35;
    int limitVariationRange = 10;

    double groundOffset = 2.0;
    double roamAcceleration = 0.5;
    double movementPenaltyScale = 2.0;
    double hungerRate = 1.7;
    double maxHappiness = 100.0;
    double hungerHappinessPenalty = 0.5;
    double thirstHappinessPenalty = 0.5;
    double lethalHunger = 100.0;
    double lethalThirst = 100.0;

    double roamFearOffset = 1.0;
    float vegetationWeight = 300.0f;
    EatBehaviorConfig eating{};
};

struct SimulationConfig {
    unsigned int terrainSize = 256;
    TerrainGenerationSettings terrain{4323122924.0, 0.6f, 5, 1.1f, 160.0f, 0.0f};
    VegetationConfig vegetation{};
    BasicEntityConfig basicEntity{};
};

}

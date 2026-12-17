#pragma once

#include <terrain_generator.hpp>

namespace Simulation {

struct VegetationConfig {
    float initialFertilityFraction = 0.1f;
    double regrowthRate = 0.15;
};

struct SimulationConfig {
    unsigned int terrainSize = 256;
    TerrainGenerationSettings terrain{4323122924.0, 0.6f, 5, 1.1f, 160.0f, 0.0f};
    VegetationConfig vegetation{};
};

}

#include <systems/vegetation_regrowth_system.hpp>
#include <world.hpp>

#include <algorithm>
#include <cmath>

namespace Simulation {

void VegetationRegrowthSystem::tick(World& world, double delta) {
    if (!world.terrain || delta <= 0.0 || !std::isfinite(delta)) {
        return;
    }

    Terrain& terrain = *world.terrain;
    const Terrain previous = terrain;

    const double regrowthRate = config_.regrowthRate;

    // fraction = 1 - e^(-regrowthRate * delta)
    const double fraction = -std::expm1(-regrowthRate * delta);

    for (std::size_t z = 0; z < terrain.depth(); ++z) {
        for (std::size_t x = 0; x < terrain.width(); ++x) {
            const TerrainCell& oldCell = previous.cellAt(x, z);
            TerrainCell& newCell = terrain.cellAt(x, z);

            // If water no plants yet
            if (oldCell.water.belowWater) {
                newCell.vegetation.amount = 0.0f;
                continue;
            }

            const float capacity = glm::clamp(oldCell.soil.fertility, 0.0f, 1.0f);
            const float amount = glm::clamp(oldCell.vegetation.amount, 0.0f, 1.0f);

            // If veg but no fert do not remove veg
            const double gap = std::max(0.0f, capacity - amount);
            newCell.vegetation.amount = static_cast<float>(amount + gap * fraction);
        }
    }
}

} // namespace Simulation

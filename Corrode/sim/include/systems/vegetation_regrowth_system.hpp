#pragma once

#include <systems/simulation_system.hpp>
#include <simulation_config.hpp>

namespace Simulation {

    class VegetationRegrowthSystem final : public SimulationSystem {
        VegetationConfig config_;
        public:
            explicit VegetationRegrowthSystem(const VegetationConfig& config = VegetationConfig{}) : config_(config) {}
            void tick(World& world, double delta) override;
    };

}

/*
    Project Corrode Simulation Engine
    vegetation_initialization_pass.hpp - Initializes edible vegetation on Terrain
*/

#pragma once

#include <terrain_pass.hpp>
#include <simulation_config.hpp>

namespace Simulation {

    class VegetationInitializationPass final : public TerrainPass {
        VegetationConfig config_;
        public:
            explicit VegetationInitializationPass(const VegetationConfig& config = VegetationConfig{}) : config_(config) {}
            void apply(
                Terrain& terrain,
                const TerrainGenerationSettings& settings
            ) const override;
    };

}

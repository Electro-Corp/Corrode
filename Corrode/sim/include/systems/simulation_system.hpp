/*
    Project Corrode Simulation Engine
    simulation_system.hpp - Interface for runtime simulation systems
*/
#pragma once

namespace Simulation {

    class World;

    class SimulationSystem {
    public:
        virtual ~SimulationSystem() = default;

        virtual void tick(World& world, double delta) = 0;
    };

}

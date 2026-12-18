/*
    Project Corrode main
*/
// C++ STD
#include <cstdlib>
#include <memory>
// Core includes
#include <core/args.hpp>
#include <common/log.hpp>
// Graphics Engine includes
#include <graphics/include/graphics.hpp>
#include <graphics/include/scene.hpp>
#include <graphics/include/camera.hpp>
#include <graphics/include/light.hpp>
// Objects
#include <core/objects/test_object.hpp>
#include <core/objects/terrain_object.hpp>
#include <core/objects/basic_creature.hpp>
#include <core/objects/basic_creature_config.hpp>
// Simulation
#include <sim/include/world.hpp>

#define VERSION_MAJOR 0
#define VERSION_MINOR 1

// Global pointer for the graphics engine
std::unique_ptr<Rendering::GraphicsEngine> graphicsEngine;

int main(int argv, char* args[]){
    const Simulation::SimulationConfig simulationConfig{};
    const unsigned int MAP_SIZE = simulationConfig.terrainSize;
    // Generate settings
    Rendering::EngineInitOptions gOptions = {"Corrode", 600, 800, 1024 * ((MAP_SIZE) / 256), MAP_SIZE};
    gOptions.clearColor = {12.0f, 50.0f, 100.0f, 255.0f};
    // Check if args override
    if(Util::doesParamExist(const_cast<char*>("-width"), argv, args)){
        try { gOptions.w = std::stoi(Util::getParam(const_cast<char*>("-width"), argv, args)); }
        catch (std::invalid_argument e) { 
            Util::Log("main", "Invalid argument to -width!\n");
            return -1;
        }
    }
    if(Util::doesParamExist(const_cast<char*>("-height"), argv, args)){
        try { gOptions.h = std::stoi(Util::getParam(const_cast<char*>("-height"), argv, args)); }
        catch (std::invalid_argument e) { 
            Util::Log("main", "Invalid argument to -height!\n");
            return -1;
        }
    }
    if(Util::doesParamExist(const_cast<char*>("-noshadows"), argv, args)){
        gOptions.shadowSize = 0;
    }
    // Create graphics engine
    graphicsEngine = std::make_unique<Rendering::GraphicsEngine>(gOptions);

    // Create test terrain
    TerrainObject terrainObject(MAP_SIZE, simulationConfig);
    // Test creature
    BasicCreature creature(BasicCreatureConfig::testPosition, simulationConfig.basicEntity);

    // Create the randomly placed creatures
    const auto spawnCoordinate = [MAP_SIZE]() {
        return std::rand() / static_cast<double>(RAND_MAX) * MAP_SIZE;
    };
    std::vector<BasicCreature> creatures;
    creatures.reserve(BasicCreatureConfig::randomSpawnCount);
    for(unsigned int i = 0; i < BasicCreatureConfig::randomSpawnCount; i++){
        const glm::vec3 position(spawnCoordinate(), BasicCreatureConfig::spawnHeight, spawnCoordinate());
        creatures.emplace_back(position, simulationConfig.basicEntity);
    }

    // Create camera
    std::shared_ptr<Rendering::Camera> camera = Rendering::Camera::create();
    camera->setPerspective(glm::radians(45.0), (float) gOptions.w / gOptions.h, 0.1f, 2500.0f);
    camera->setPosition(glm::vec3(128.0f, 340.0f, 380.0f));
    camera->setForward(glm::normalize(glm::vec3(0.0f, -300.0f, -252.0f)));
    camera->control->attachWindow(graphicsEngine->getWindow(), &(graphicsEngine->userPointers));

    // Lighting
    Rendering::Light sun(
        glm::vec3(1.0, 1.0, 1.0), // color
        glm::vec3(1.0, 1.0, 1.0), // ambient
        glm::vec3(1.0, 1.0, 1.0), // specular
        glm::vec3(1.0, 1.0, 1.0), // diffuse
        glm::vec3(MAP_SIZE + 250.0f, 350.0f,  MAP_SIZE + 250.0f) // position
    );

    // Create scene
    Rendering::Scene scene;
    scene.addDrawable(terrainObject.getDrawable());
    scene.addDrawable(creature.getDrawable());

    // Create world
    Simulation::World world(simulationConfig);
    world.terrain = terrainObject.getTerrain();
    // Add creature
    world.addEntity(creature.getEntity());

    // Add all the creatures
    for(int i = 0; i < creatures.size(); i++){
        scene.addDrawable(creatures[i].getDrawable());
        world.addEntity(creatures[i].getEntity());
    }

    double lastTime = glfwGetTime();
    while(1){
        // TODO: Make some way for this to be in a "scene" like thing
        // but still keep Rendering::Scene completely isolated 
        terrainObject.tick(graphicsEngine->getWindow());
        creature.tick();
        for(int i = 0; i < creatures.size(); i++) creatures[i].tick();
        // Tick World
        world.tick(glfwGetTime() - lastTime);
        lastTime = glfwGetTime();
        // Tick Graphics Engine
        if(graphicsEngine->tick(scene, *camera, sun) < 0) break;
    }

    return 0;
}

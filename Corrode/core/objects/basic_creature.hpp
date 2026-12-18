/*
    Project Corrode
    basic_creature.hpp - Extends Object to create a small little box that can do stuff
*/
#pragma once

// Graphics
#include <graphics/include/drawables/mesh.hpp>
#include <graphics/include/shader.hpp>
// Core
#include <core/object.hpp>
#include <common/log.hpp>
// Sim
#include <entities/basic_entity.hpp>

class BasicCreature : public Object {
private:
    // Basic entity
    std::shared_ptr<Simulation::BasicEntity> entity;
    // Shaders
    std::shared_ptr<Rendering::ShaderProgram> shaderProgram;
    glm::vec3 displayedColor_;
    double feedingUntil_ = 0.0;

public:
    BasicCreature(glm::vec3 position = glm::vec3(0.0f),
                  const Simulation::BasicEntityConfig& config = {});

    void tick() override;

    // Getters/Setter
    std::shared_ptr<Simulation::BasicEntity> getEntity() { return entity; }
};

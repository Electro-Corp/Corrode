/*
    Project Corrode
    basic_creature.cpp - Extends Object to create a small little box that can do stuff
*/

#include <core/objects/basic_creature.hpp>
#include <core/objects/basic_creature_config.hpp>
#include <glad.h>
#include <iterator>
#include <numeric>
#include <utility>

BasicCreature::BasicCreature(glm::vec3 position, const Simulation::BasicEntityConfig& config) {
    namespace cube = BasicCreatureConfig;
    std::vector<Drawable::Vertex> vertices;
    vertices.reserve(std::size(cube::vertices));
    for (const auto& vertex : cube::vertices) {
        vertices.emplace_back(vertex.position, glm::vec2(0.0f), vertex.normal);
    }
    std::vector<std::uint32_t> indices(vertices.size());
    std::iota(indices.begin(), indices.end(), 0u);

    auto* vertex = new Rendering::Shader(cube::vertexShader, Rendering::VERTEX);
    auto* fragment = new Rendering::Shader(cube::fragmentShader, Rendering::FRAGMENT);
    this->shaderProgram = std::make_shared<Rendering::ShaderProgram>(vertex, fragment);
    glUseProgram(shaderProgram->getShaderProgram());
    displayedColor_ = cube::color;
    shaderProgram->setVec3("cubeColor", displayedColor_);
    shaderProgram->setFloat("ambientStrength", cube::ambientStrength);
    shaderProgram->setFloat("specularStrength", cube::specularStrength);
    shaderProgram->setFloat("shininess", cube::shininess);

    this->drawable = std::make_shared<Drawable::Mesh>(std::move(vertices), std::move(indices),
                                                      std::vector<Drawable::Texture>{}, shaderProgram);
    this->entity = std::make_shared<Simulation::BasicEntity>(config);
    this->transform.setPosition(position);
    this->entity->transform = this->transform;
    this->transform.Scale(glm::vec3(cube::scale));
}

void BasicCreature::tick(){
    this->transform.setPosition(entity->transform.getPosition());
    this->drawable->transform = this->transform;

    namespace cube = BasicCreatureConfig;
    const double now = glfwGetTime();
    if (entity->ateThisTick()) {
        feedingUntil_ = now + cube::feedingFlashSeconds;
    }

    glm::vec3 color = cube::color;
    if (entity->isDead()) {
        color = cube::deadColor;
    } else if (now < feedingUntil_) {
        color = cube::feedingColor;
    } else if (entity->isHungry()) {
        color = cube::hungryColor;
    }

    if (color != displayedColor_) {
        glUseProgram(shaderProgram->getShaderProgram());
        shaderProgram->setVec3("cubeColor", color);
        displayedColor_ = color;
    }
}

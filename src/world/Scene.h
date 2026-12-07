#pragma once
// Scene.h: everything one room has. Both rooms use this same struct with different values.
// FROM: Project 1 Entities.h (the idea: plain structs holding the game's data); NEW: what a room holds
#include <string>
#include <vector>
#include <glm/glm.hpp>
#include "SceneObject.h"
#include "Ground.h"
#include "Boundaries.h"
#include "Lights.h"
#include "Shader.h"
#include "Interactable.h"

struct Scene {
    std::string name;                        // shown on screen later
    std::vector<SceneObject> objects;        // every placed model (>= 8 different ones per room)
    std::vector<Interactable> interactables; // the interactive ones (2 per room = 4 in total)
    Ground ground;                           // the floor
    Boundaries bounds;                       // invisible walls
    SceneLights lights;                      // directional + point lamps + spot
    glm::vec3 spawn = glm::vec3(0.0f);       // where the player starts in this room
    float spawnYaw = -90.0f;                 // which way the player faces at the start
    glm::vec3 sceneMin = glm::vec3(-10.0f);  // corners of the whole room (Top/Front/Side views use these later)
    glm::vec3 sceneMax = glm::vec3(10.0f);
    glm::vec3 clearColor = glm::vec3(0.0f);  // background colour
};

void drawScene(Scene& scene, Shader& shader);   // floor, then every object

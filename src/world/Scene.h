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
#include "Config.h"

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
    // NEW: Top/Front/Side views cut this much off the side facing the camera (x = side view, y = top view,
    // z = front view), so a room with a ceiling and walls can be seen inside. 0 = cut nothing.
    glm::vec3 viewCutaway = glm::vec3(0.0f);
    // NEW: per room, because a small room needs slower walking and a closer third person camera
    float moveSpeed      = MOVE_SPEED;       // walking speed (units per second)
    float cameraDistance = TPS_DISTANCE;     // third person: how far behind the player the camera floats
    float cameraHeight   = TPS_HEIGHT;       // third person: how high above the feet (must stay under the ceiling)
    // NEW: a lamp that can be switched on: its object index and which point light it controls (-1 = no lamp)
    int lampObject = -1;
    int lampLight  = 0;
};

void drawScene(Scene& scene, Shader& shader);   // floor, then every object

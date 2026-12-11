#pragma once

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
    std::vector<SceneObject> objects;        // every placed model 
    std::vector<Interactable> interactables; // the interactive ones 
    Ground ground;                           // the floor
    Boundaries bounds;                       // invisible walls
    SceneLights lights;                      // directional + point lamps + spot
    glm::vec3 spawn = glm::vec3(0.0f);       // where the player starts in this room
    float spawnYaw = -90.0f;                 // which way the player faces at the start
    glm::vec3 sceneMin = glm::vec3(-10.0f);  // corners of the whole room 
    glm::vec3 sceneMax = glm::vec3(10.0f);
    glm::vec3 clearColor = glm::vec3(0.0f);  // background colour
    glm::vec3 viewCutaway = glm::vec3(0.0f); //what will we remove depending on the camera view (0,0,0 = nothing removed)
    float moveSpeed      = MOVE_SPEED;       // walking speed 
    float cameraDistance = TPS_DISTANCE;     // how far behind the player the camera floats
    float cameraHeight   = TPS_HEIGHT;       // how high above the feet (must stay under the ceiling)
    int lampObject = -1;   //because we have a side lamp in scen2 
    int lampLight  = 0;
};

void drawScene(Scene& scene, Shader& shader);   // floor, then every object

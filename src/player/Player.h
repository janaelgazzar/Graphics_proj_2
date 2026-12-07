#pragma once
// Player.h: the character the keyboard moves (in Lab 4 the keys moved the camera; now they move the player)
#include <glm/glm.hpp>
#include "Model.h"
#include "Shader.h"
#include "Boundaries.h"

struct Player {
    Model* model = nullptr;               // the player's 3D model (nullptr = not loaded yet, then nothing is drawn)
    glm::vec3 position = glm::vec3(0.0f); // where the FEET are (y stays 0 = on the ground)
    float yaw = -90.0f;                   // left/right angle in degrees (-90 = looking down -Z, like Lab 4)
    float pitch = 0.0f;                   // up/down angle in degrees
    float scale = 1.0f;                   // model size
    float modelYawOffset = 0.0f;          // extra turn if the model file faces a different way than +Z
};

extern Player player;                     // the one player (made in Player.cpp), like Project 1's extern lists

glm::vec3 playerFront();                  // direction on the GROUND the player faces (y = 0)
glm::vec3 playerRight();                  // direction to the player's right
glm::vec3 playerLookDir();                // direction the eyes look (includes pitch)
void placePlayer(glm::vec3 position, float yaw);          // put the player somewhere (scene start)
bool updatePlayer(float dt, const Boundaries& bounds, float moveSpeed);   // keys -> move/turn; returns true if a wall was hit
void drawPlayer(Shader& shader);

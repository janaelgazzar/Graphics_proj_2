#pragma once
#include <glm/glm.hpp>
#include "Model.h"
#include "Shader.h"
#include "Boundaries.h"

struct Player {
    Model* model = nullptr;//player mdoel law null nothing to draw
    glm::vec3 position = glm::vec3(0.0f); // feet fein . y 0 ground
    float yaw = -90.0f; //basa fein 0 x 90 z 180 -x -90 -z
    float pitch = 0.0f; //up +ve an d downangle in deg 0 odam 
    float scale = 1.0f; // model size
    float modelYawOffset = 0.0f;  //turn law faces diff way.e7teyaty law 8ayarna el model
};
//created in another file
extern Player player; //our player

glm::vec3 playerFront(); //direction in facing men el ard
glm::vec3 playerRight(); // direction to my right
glm::vec3 playerLookDir(); //direction eyes look
void placePlayer(glm::vec3 position, float yaw);// put the player somewhere zay awel el scene
bool updatePlayer(float dt, const Boundaries& bounds, float moveSpeed);   //use keys to move and turn returns true if a wall was hit
void drawPlayer(Shader& shader);

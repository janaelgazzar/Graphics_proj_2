#pragma once
#include <glm/glm.hpp>
#include "Shader.h"

struct Ground {
    unsigned int VAO = 0;        
    unsigned int texture = 0;   
};


void initGround(Ground& g, float halfSize, float tiles, const char* texturePath,
                glm::vec3 backupColour = glm::vec3(0.5f));
void drawGround(const Ground& g, Shader& shader);

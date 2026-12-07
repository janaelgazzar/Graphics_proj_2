#pragma once
// Ground.h: a big textured square at y = 0 for the player to walk on
#include <glm/glm.hpp>
#include "Shader.h"

struct Ground {
    unsigned int VAO = 0;        // the quad's vertex setup
    unsigned int texture = 0;    // floor image
};

// halfSize = half the width (10 -> floor from -10 to +10), tiles = how many times the image repeats,
// backupColour = checkerboard colour used only if the image file is missing
void initGround(Ground& g, float halfSize, float tiles, const char* texturePath,
                glm::vec3 backupColour = glm::vec3(0.5f));
void drawGround(const Ground& g, Shader& shader);

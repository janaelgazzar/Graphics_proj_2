#pragma once
// Boundaries.h: invisible walls. The player can't go past minX/maxX (left/right) or minZ/maxZ (forward/back)
#include <glm/glm.hpp>

struct Boundaries {
    float minX = -10.0f, maxX = 10.0f;   // left / right walls
    float minZ = -10.0f, maxZ = 10.0f;   // back / front walls
};

bool clampToBounds(const Boundaries& b, glm::vec3& pos);   // pushes pos back inside, returns true if it hit a wall

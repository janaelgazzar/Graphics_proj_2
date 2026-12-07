// Boundaries.cpp: rooms are rectangles, so clamping X and Z is enough
// FROM: Lab 4 Lab4Camera.cpp scrollCallback (glm::clamp, there used to keep the fov between 10 and 100)
// NEW: using it on the player's x and z, and returning "hit a wall"
#include "Boundaries.h"

bool clampToBounds(const Boundaries& b, glm::vec3& pos) {
    glm::vec3 before = pos;                          // remember where we were
    pos.x = glm::clamp(pos.x, b.minX, b.maxX);       // keep x between the left and right walls
    pos.z = glm::clamp(pos.z, b.minZ, b.maxZ);       // keep z between the back and front walls
    return pos.x != before.x || pos.z != before.z;   // changed = we hit a wall (for the bonus sound later)
}

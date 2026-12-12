#include "Boundaries.h"

bool clampToBounds(const Boundaries& b, glm::vec3& pos) {
    glm::vec3 before = pos;                          //original position
    pos.x = glm::clamp(pos.x, b.minX, b.maxX);       //keeps x between the left and right walls
    pos.z = glm::clamp(pos.z, b.minZ, b.maxZ);       //keeps z between the back and front walls
    return pos.x != before.x || pos.z != before.z;   //true law khabtna wall 
}

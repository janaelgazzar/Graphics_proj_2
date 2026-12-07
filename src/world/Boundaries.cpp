// Boundaries.cpp
//
// WHAT GOES HERE:
//   pos.x = glm::clamp(pos.x, minX, maxX); pos.z = glm::clamp(pos.z, minZ, maxZ); return true if a value was changed.
//
// WHY:
//   Room walls are axis-aligned, so clamping X and Z is enough; no real collision detection needed.
//   Returning hitWall lets you play the bonus 'hitting boundaries' sound.
//
// LEARN IT FROM:
//   Lab 4 scrollCallback glm::clamp

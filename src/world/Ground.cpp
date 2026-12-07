// Ground.cpp
//
// WHAT GOES HERE:
//   A quad (2 triangles, EBO) at y = 0 with 8 floats per vertex: position, normal (0,1,0), texcoords
//   (0..N so the texture repeats N times with GL_REPEAT). Draw with the SAME lighting shader as the models.
//
// WHY:
//   Same vertex layout as the Lab 5 cube (pos, normal, uv), so the floor is lit by all 3 lights too.
//   Normal must be (0,1,0) or the floor will be black.
//
// LEARN IT FROM:
//   Lab 5 4_lighting_maps.cpp vertex data (8 floats per vertex) - Lab 3 EBO

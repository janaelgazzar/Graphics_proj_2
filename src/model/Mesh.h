// Mesh.h
//
// WHAT GOES HERE:
//   struct Vertex { Position, Normal, TexCoords }; struct Texture { id, type, path };
//   class Mesh { vertices, indices, textures, VAO; Draw(shader); setupMesh(); }
//
// WHY:
//   An imported model is several meshes (the backpack: bag, straps, hatchet). EASIEST: copy the lab's mesh.h
//   (header-only) and leave Mesh.cpp empty/delete it.
//   IMPORTANT: Draw() names the samplers "material.texture_diffuse1", "material.texture_specular1" ... so your
//   lighting shader must have them INSIDE a struct called material (see shaders/lighting.frag).
//
// LEARN IT FROM:
//   Model Loading lab mesh.h + 'Model Loading!' PDF - learnopengl.com/Model-Loading/Mesh

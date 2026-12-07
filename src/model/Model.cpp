// Model.cpp
//
// WHAT GOES HERE:
//   If you split model.h: Assimp::Importer ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenNormals),
//   walk nodes recursively, convert each aiMesh to Mesh, load diffuse + specular textures with a cache.
//
// WHY:
//   aiProcess_GenNormals matters a lot now: lighting needs normals, and some free models have none.
//
// LEARN IT FROM:
//   model.h loadModel()/processNode()/processMesh()

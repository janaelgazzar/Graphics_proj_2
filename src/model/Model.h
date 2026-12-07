// Model.h
//
// WHAT GOES HERE:
//   class Model { meshes, textures_loaded, directory; Model(path); Draw(shader); loadModel; processNode;
//   processMesh; loadMaterialTextures; } + TextureFromFile().
//
// WHY:
//   Requirement: load models from .obj/.fbx and texture them. EASIEST: copy the lab's model.h and leave Model.cpp
//   empty/delete it. Add one thing the lab lacks: compute the min/max corner of all vertices (bounding box). You need it
//   to know how big an object is (interaction distance, camera framing, putting things ON the floor).
//
// LEARN IT FROM:
//   Model Loading lab model.h + PDF - learnopengl.com/Model-Loading/Assimp - /Model-Loading/Model

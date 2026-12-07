// Texture.cpp
//
// WHAT GOES HERE:
//   stbi_set_flip_vertically_on_load(true) -> stbi_load -> glGenTextures/glBindTexture -> glTexImage2D (GL_RED/RGB/RGBA
//   by channel count) -> glGenerateMipmap -> wrap GL_REPEAT (so the floor texture tiles) -> MIN filter
//   GL_LINEAR_MIPMAP_LINEAR, MAG filter GL_LINEAR (never a mipmap option for MAG) -> stbi_image_free.
//
// WHY:
//   This is the exact pipeline on Lab 5 page 5 (container.jpg -> stbi_load -> glTexImage2D -> texture()).
//   Careful: model.h already calls stbi_load with its own flip setting; keep the flip setting the same for both.
//
// LEARN IT FROM:
//   Lab 5 'Textures (recap)' - model.h TextureFromFile() - learnopengl.com/Getting-started/Textures

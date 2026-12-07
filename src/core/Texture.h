#pragma once
// Texture.h: load one image into an OpenGL texture (for things that are not models, like the floor)
// learnopengl.com/Getting-started/Textures
class Shader;                                                // "a Shader class exists" (full code in Shader.h)

unsigned int loadTexture(const char* path);                  // returns the texture id, or 0 if the file is missing
unsigned int makeCheckerTexture(float r, float g, float b);  // backup texture made in code (like Lab 5 makeContainerTexture)
unsigned int makeColourTexture(float r, float g, float b);  // 1x1 texture of one colour (parts of a model without an image)
unsigned int blackTexture();                                 // 1x1 black texture = "no shine" (made once, reused)
void bindNoShine(Shader& shader);                            // put the black texture in the specular slot before drawing

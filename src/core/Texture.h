#pragma once
//load one image into an OpenGL texture for the non model stuff like floor
class Shader; //like include
unsigned int loadTexture(const char* path); // returns the texture id img 0 if missing
unsigned int makeCheckerTexture(float r, float g, float b); // backup texture made in code like lab 5 makeContainerTexture
unsigned int makeColourTexture(float r, float g, float b);  // 1x1 px texture of one colour law 7eta men model with no image
unsigned int blackTexture();   // 1x1 black texture no sjine
void bindNoShine(Shader& shader);  // putblack texture in specular slot abl drawing.di el shininess slot ig

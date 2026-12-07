// Shader.cpp
//
// WHAT GOES HERE:
//   Bodies: read the two files from shaders/ (ifstream -> stringstream), glCreateShader/glCompileShader,
//   glCreateProgram/glLinkProgram, checkCompileErrors prints the info log, setters use glGetUniformLocation + glUniform*.
//
// WHY:
//   Same reason as Shader.h. Lab 1-3 kept shader code inside the .cpp as strings; the Model Loading lab moved it to
//   model.vert/model.frag files. Files are better here because you will edit the lighting shader a lot.
//
// LEARN IT FROM:
//   lab shader.h - learnopengl.com/Getting-started/Shaders

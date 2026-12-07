// Lights.h
//
// WHAT GOES HERE:
//   struct DirLight { direction; ambient; diffuse; specular; };
//   struct PointLight { position; constant; linear; quadratic; ambient; diffuse; specular; };
//   struct SpotLight { position; direction; cutOff; outerCutOff; constant; linear; quadratic; ambient; diffuse; specular; };
//
// WHY:
//   Requirement: >= 3 lights, each a different type. Same fields as the GLSL structs so uploading is 1-to-1.
//
// LEARN IT FROM:
//   Lab 5 ch.5 'Light casters' and ch.6 'Multiple lights' (6_multiple_lights.cpp) - learnopengl.com/Lighting/Light-casters

#pragma once
// LightManager.h: sends a scene's lights to the shader, and lets keys change the lamps
#include "Lights.h"
#include "Shader.h"

extern float lampBrightness;                                   // 1 = normal, changed with + / - keys

void updateLights(float dt);                                   // read the + / - keys
void uploadLights(Shader& shader, const SceneLights& lights);  // all the setVec3 / setFloat calls of Lab 5

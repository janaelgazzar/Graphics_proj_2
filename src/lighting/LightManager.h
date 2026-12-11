#pragma once
//to send a scenes lights to the shader and lets keys change the lamps
#include "Lights.h"
#include "Shader.h"

extern float lampBrightness;    // 1 = normal, changed with + / - keys

void updateLights(float dt);//read +- changing brighness lamp
void uploadLights(Shader& shader, const SceneLights& lights);//take scenes lights and send value to shader

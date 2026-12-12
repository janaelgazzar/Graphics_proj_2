#pragma once
#include "Scene.h"
#include "Lights.h"

extern bool horrorOn;

void toggleHorror();                              
void updateHorror(float dt, Scene& scene);        
void applyHorrorToLights(SceneLights& lights);    

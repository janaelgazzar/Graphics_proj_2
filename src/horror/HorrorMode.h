#pragma once
// HorrorMode.h: one key toggles horror in any scene at any time: camera shake + creepy lights + objects moving alone
#include "Scene.h"
#include "Lights.h"

extern bool horrorOn;

void toggleHorror();                              // H key
void updateHorror(float dt, Scene& scene);        // camera shake + objects moving on their own
void applyHorrorToLights(SceneLights& lights);    // flicker / red / sway, on a COPY of the scene's lights

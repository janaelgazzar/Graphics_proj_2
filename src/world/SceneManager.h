#pragma once
// SceneManager.h: both rooms are loaded at start-up, keys 1/2 switch between them any time, any order
#include "Scene.h"

extern Scene scenes[2];        // scenes[0] = room A, scenes[1] = room B
extern int currentScene;       // which one we are in

void initScenes();             // load both rooms (after loadAllModels)
void switchScene(int index);   // go to a room and put the player at its start point
Scene& activeScene();          // the room we are in now

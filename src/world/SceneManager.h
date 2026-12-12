#pragma once
//both rooms loaded at start, keys 1/2 switch any time any order
#include "Scene.h"

extern Scene scenes[2];        //scenes[0] = room A corridor, scenes[1] = room B patient room
extern int currentScene;       //e7na fe anhy room

void initScenes();             //load both rooms (ba3d loadAllModels)
void switchScene(int index);   //go to a room we put el player at its start. index = 0 or 1
Scene& activeScene();          //el room e7na feeha now

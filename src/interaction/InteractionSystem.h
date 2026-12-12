#pragma once
//finds el object ely a2dar a use, starts it on E, we yerga3 kol 7aga after
#include "Scene.h"

extern int candidateInteractable;    //index in scene.interactables ely a2dar a use now (-1 = none). HUD shows "Press E"
extern int activeInteractable;       //el wa7ed ely playing now (-1 = none)

bool interactionBusy();                              //true while an interaction sha8ala so el player cant move
bool chartOpen(const Scene& scene);                  //true lama el notice board chart on screen. scene = el room
void updateInteractions(float dt, Scene& scene);     //kol frame. dt = sec since last frame, scene = el room
void cancelInteraction(Scene& scene);                //stop at once (abl switching rooms). scene = el room

#pragma once
// InteractionSystem.h: finds the object you can use, starts it on E, and puts everything back after
#include "Scene.h"

extern int candidateInteractable;    // index in scene.interactables you could use now (-1 = none) -> HUD "Press E"
extern int activeInteractable;       // the one playing now (-1 = none)

bool interactionBusy();
bool chartOpen(const Scene& scene);                  // NEW: the notice board chart is on screen (camera arrived at the board)                              // true while an interaction plays (player can't move)
void updateInteractions(float dt, Scene& scene);     // every frame
void cancelInteraction(Scene& scene);                // stop at once (before switching scenes)

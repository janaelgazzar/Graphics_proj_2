#pragma once
// CameraViews.h: the Top / Front / Side / Perspective buttons. Each view shows the WHOLE room; the player still moves.
#include "Scene.h"

enum ViewMode { VIEW_NORMAL, VIEW_TOP, VIEW_FRONT, VIEW_SIDE };

extern ViewMode currentView;            // which view is on (VIEW_NORMAL = following the player)

void setView(ViewMode view);            // Top / Front / Side buttons
void pressPerspective();                // Perspective button: back to normal, or swap first <-> third person
void applyCameraView(const Scene& scene);   // call AFTER updateCamera: replaces the camera in Top/Front/Side
const char* viewName();                 // text for the HUD, e.g. "Top view"

#pragma once
#include "Scene.h"

enum ViewMode { VIEW_NORMAL, VIEW_TOP, VIEW_FRONT, VIEW_SIDE };

extern ViewMode currentView;           

void setView(ViewMode view);           
void pressPerspective();                
void applyCameraView(const Scene& scene);   
const char* viewName();                 

#pragma once
// ModelLibrary.h: loads every model ONCE before the game loop (the lab rule) and gives each a name
#include <string>
#include "Model.h"

void loadAllModels();                       // call once in initGame, after the OpenGL window exists
Model* getModel(const std::string& name);   // get a loaded model by name (nullptr if it doesn't exist)

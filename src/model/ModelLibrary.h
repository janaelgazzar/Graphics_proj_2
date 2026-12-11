#pragma once

#include <string>
#include "Model.h"

void loadAllModels();                       // call once in initGame 
Model* getModel(const std::string& name);   // get a loaded model by name 

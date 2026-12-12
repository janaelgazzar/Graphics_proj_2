#pragma once
#include <glm/glm.hpp>

enum CamPhase { CAM_IDLE, CAM_GOING, CAM_HOLDING, CAM_RETURNING };

extern CamPhase camPhase;                                

void startCameraTransition(glm::vec3 pos, glm::vec3 target);   
void returnCamera();                                     
void cancelCameraTransition();                           
void updateCameraTransition(float dt);                   

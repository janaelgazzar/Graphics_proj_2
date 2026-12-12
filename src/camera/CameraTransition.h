#pragma once
#include <glm/glm.hpp>
//smooth cam flight lel object lama E pressed we back

enum CamPhase { CAM_IDLE, CAM_GOING, CAM_HOLDING, CAM_RETURNING };//idle = normal cam, going = flying there, holding = wa2ef there, returning = flying back

extern CamPhase camPhase;                                //el phase now. other files read it

void startCameraTransition(glm::vec3 pos, glm::vec3 target);   //pos = where cam goes, target = what it looks at
void returnCamera();                                     //fly back lel normal cam
void cancelCameraTransition();                           //stop at once no flying
void updateCameraTransition(float dt);                   //kol frame. dt = sec since last frame

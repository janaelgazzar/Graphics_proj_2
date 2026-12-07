#pragma once
// CameraTransition.h: after E, the camera flies smoothly to the object's camera spot, waits, then flies back
#include <glm/glm.hpp>

enum CamPhase { CAM_IDLE, CAM_GOING, CAM_HOLDING, CAM_RETURNING };

extern CamPhase camPhase;                                 // what the camera is doing now

void startCameraTransition(glm::vec3 pos, glm::vec3 target);   // fly to this eye position, looking at target
void returnCamera();                                      // fly back to the normal camera
void cancelCameraTransition();                            // jump back at once (used when switching scenes)
void updateCameraTransition(float dt);                    // call AFTER updateCamera / applyCameraView

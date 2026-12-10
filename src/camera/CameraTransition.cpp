// CameraTransition.cpp
// NEW: not in the labs. It uses glm::mix (the same mix(a, b, factor) as GLSL mix, e.g. Lab 3's u_Highlight)
//      to blend between the normal camera and the object's camera.
#include "CameraTransition.h"
#include "Camera.h"

CamPhase camPhase = CAM_IDLE;
static glm::vec3 objectPos, objectTarget;    // the object's camera spot
static float blend = 0.0f;                   // 0 = normal camera, 1 = object camera
const float TRANSITION_TIME = 0.5f;          // seconds to fly there (and back); 0.5 instead of 1 so interactions feel snappier

void startCameraTransition(glm::vec3 pos, glm::vec3 target) {
    objectPos = pos;                         // where to fly to
    objectTarget = target;                   // what to look at there
    camPhase = CAM_GOING;                    // start flying
}

void returnCamera() {
    if (camPhase != CAM_IDLE) camPhase = CAM_RETURNING;   // fly back
}

void cancelCameraTransition() {
    camPhase = CAM_IDLE;                     // stop at once
    blend = 0.0f;
}

void updateCameraTransition(float dt) {
    if (camPhase == CAM_IDLE) return;        // nothing to do: keep the normal camera

    if (camPhase == CAM_GOING) {
        blend += dt / TRANSITION_TIME;       // time-based: 1 second from 0 to 1
        if (blend >= 1.0f) { blend = 1.0f; camPhase = CAM_HOLDING; }   // arrived: hold while the animation plays
    } else if (camPhase == CAM_RETURNING) {
        blend -= dt / TRANSITION_TIME;       // back from 1 to 0
        if (blend <= 0.0f) { blend = 0.0f; camPhase = CAM_IDLE; }      // home: normal navigation again
    }

    float s = blend * blend * (3.0f - 2.0f * blend);   // "smoothstep": starts slow, ends slow (same as GLSL smoothstep)
    cameraPos = glm::mix(cameraPos, objectPos, s);     // blend the eye between normal and object camera
    cameraTarget = glm::mix(cameraTarget, objectTarget, s);   // blend what we look at
    cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);            // normal up during the flight
    useOrtho = false;                                  // perspective while looking at the object
}

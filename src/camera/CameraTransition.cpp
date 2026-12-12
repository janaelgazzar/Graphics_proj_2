#include "CameraTransition.h"
#include "Camera.h"//cameraPos, cameraTarget, cameraUp we change them hena

CamPhase camPhase = CAM_IDLE;//start with no flight
static glm::vec3 objectPos, objectTarget;//where to fly to and what to look at there
static float blend = 0.0f;//0 = normal camera 1 = object camera
const float TRANSITION_TIME = 0.5f;//sec to fly there (we back)

void startCameraTransition(glm::vec3 pos, glm::vec3 target) {//called when E is pressed on an object. pos = cam spot, target = look at
    objectPos = pos;//where to go
    objectTarget = target;//what to look at
    camPhase = CAM_GOING;//start flying to the object
}

void returnCamera() {//cam returns to normal
    if (camPhase != CAM_IDLE) camPhase = CAM_RETURNING;//law flying or holding start going back
}

void cancelCameraTransition() {//stop at once (switching rooms)
    camPhase = CAM_IDLE;//no flight
    blend = 0.0f;//fully normal cam
}

void updateCameraTransition(float dt) {//dt = sec since last frame
    if (camPhase == CAM_IDLE) return;//no flight keep el normal cam

    if (camPhase == CAM_GOING) {
        blend += dt / TRANSITION_TIME;//from 0 to 1
        if (blend >= 1.0f) { blend = 1.0f; camPhase = CAM_HOLDING; }//arrived to object
    } else if (camPhase == CAM_RETURNING) {
        blend -= dt / TRANSITION_TIME;//from 1 to 0
        if (blend <= 0.0f) { blend = 0.0f; camPhase = CAM_IDLE; }//arrived back to normal
    }

    float s = blend * blend * (3.0f - 2.0f * blend);//smoothstep makes 0 -> 1 smoother: slow start slow end
    cameraPos = glm::mix(cameraPos, objectPos, s);//blend where we are
    cameraTarget = glm::mix(cameraTarget, objectTarget, s);//blend what we look at
    cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);//up = y (top view changes it so reset)
    useOrtho = false;//perspective
}

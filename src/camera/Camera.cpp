// Camera.cpp: both modes are just glm::lookAt with a different eye position
// FROM: Lab 4 Lab4Camera.cpp main() (glm::lookAt(pos, pos + front, up), glm::perspective, glm::ortho with a half-height)
// NEW: the third person eye position, the shake offset, following the player instead of moving freely
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>                                 // std::max
#include "Camera.h"
#include "Player.h"
#include "Config.h"

CameraMode cameraMode = THIRD_PERSON;              // start in third person so you can see the player
glm::vec3 cameraPos = glm::vec3(0.0f, 2.0f, 5.0f);
glm::vec3 cameraTarget = glm::vec3(0.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
glm::vec3 shakeOffset = glm::vec3(0.0f);
bool useOrtho = false;
glm::vec2 orthoNeed = glm::vec2(10.0f);

void toggleCameraMode() {
    cameraMode = (cameraMode == FIRST_PERSON) ? THIRD_PERSON : FIRST_PERSON;   // swap
}

void updateCamera() {
    useOrtho = false;                                       // normal view: perspective (CameraViews may change this after)
    cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);                 // normal up
    glm::vec3 head = player.position + glm::vec3(0.0f, EYE_HEIGHT, 0.0f);   // the player's eyes
    if (cameraMode == FIRST_PERSON) {
        cameraPos = head;                                   // eye = the player's eyes
        cameraTarget = head + playerLookDir();              // look where the player looks (Lab 4: pos + front)
    } else {                                                // NEW: third person (no lab has this)
        cameraPos = player.position                         // start at the feet
                  - playerFront() * TPS_DISTANCE            // go back behind the player
                  + glm::vec3(0.0f, TPS_HEIGHT, 0.0f);      // and up, over the shoulder
        cameraTarget = head + playerLookDir() * 2.0f;       // look a bit past the head (pitch still works)
    }
}

glm::mat4 getViewMatrix() {
    // lookAt(eye, target, up) builds the view matrix (Lab 4). The shake moves eye AND target so the view jitters.
    return glm::lookAt(cameraPos + shakeOffset, cameraTarget + shakeOffset, cameraUp);
}

glm::mat4 getProjectionMatrix(float aspect) {
    if (useOrtho) {
        // FROM: Lab 4 (orthoHalfW = orthoHalfH * aspect; glm::ortho(-halfW, halfW, -halfH, halfH, near, far))
        // NEW: pick the half-height so BOTH the needed width and height fit, whatever the window shape
        float halfH = std::max(orthoNeed.y, orthoNeed.x / aspect);
        float halfW = halfH * aspect;
        return glm::ortho(-halfW, halfW, -halfH, halfH, NEAR_PLANE, FAR_PLANE);
    }
    return glm::perspective(glm::radians(FOV), aspect, NEAR_PLANE, FAR_PLANE);   // Lab 4 perspective
}

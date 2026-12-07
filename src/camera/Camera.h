#pragma once
// Camera.h: the camera is attached to the player. Two modes: first person (eyes) and third person (behind/above).
#include <glm/glm.hpp>

enum CameraMode { FIRST_PERSON, THIRD_PERSON };

extern CameraMode cameraMode;      // which of the two modes is on
extern glm::vec3 cameraPos;        // where the eye is (used for lighting viewPos too)
extern glm::vec3 cameraTarget;     // the point the eye looks at
extern glm::vec3 cameraUp;         // which way is "up" on screen (changes only in the Top view)
extern glm::vec3 shakeOffset;      // added to the eye for the horror camera shake (0 = no shake)
extern bool useOrtho;              // true in the Top/Front/Side views (orthographic projection, Lab 4)
extern float orthoNear;            // NEW: near plane in ortho (bigger = cuts off the ceiling / near wall)
extern glm::vec2 orthoNeed;        // half width / half height of the area that must fit on screen in ortho

void toggleCameraMode();                       // first person <-> third person
void updateCamera();                           // follow the player (call after the player moved)
glm::mat4 getViewMatrix();                     // lookAt(eye, target, up)
glm::mat4 getProjectionMatrix(float aspect);   // perspective, or ortho in the Top/Front/Side views

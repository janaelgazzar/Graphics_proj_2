// CameraViews.cpp
// FROM: Lab 4 Lab4Camera.cpp (lookAt + glm::ortho with an adjustable half-height; the note that lookAt breaks
//       when the look direction is parallel to up)
// NEW: computing the eye and the ortho size from the room's corners so the whole room fits
#include "CameraViews.h"
#include "Camera.h"
#include "Config.h"                 // NEAR_PLANE

ViewMode currentView = VIEW_NORMAL;

void setView(ViewMode view) {
    currentView = view;                                   // just remember it; applyCameraView does the work
}

void pressPerspective() {
    if (currentView != VIEW_NORMAL)                       // in Top/Front/Side: go back to normal navigation
        currentView = VIEW_NORMAL;
    else                                                  // already normal: swap the two perspective cameras
        toggleCameraMode();
}

void applyCameraView(const Scene& scene) {
    if (currentView == VIEW_NORMAL) return;               // normal: keep the camera updateCamera made

    glm::vec3 centre = (scene.sceneMin + scene.sceneMax) * 0.5f;   // middle of the room
    glm::vec3 size = scene.sceneMax - scene.sceneMin;              // room width (x), height (y), depth (z)
    const float DISTANCE = 40.0f;                         // how far away the camera floats (inside FAR_PLANE = 100)
    const float MARGIN = 1.1f;                            // 10% extra space around the room

    useOrtho = true;                                      // flat projection, like Lab 4's ORTHOGRAPHIC mode
    cameraTarget = centre;                                // always look at the middle of the room

    if (currentView == VIEW_TOP) {
        cameraPos = centre + glm::vec3(0.0f, DISTANCE, 0.0f);    // high above
        cameraUp = glm::vec3(0.0f, 0.0f, -1.0f);                 // looking straight down, "up" can't be (0,1,0): use -Z
        orthoNeed = glm::vec2(size.x, size.z) * 0.5f * MARGIN;   // must fit the room's width and depth
    } else if (currentView == VIEW_FRONT) {
        cameraPos = centre + glm::vec3(0.0f, 0.0f, DISTANCE);    // in front (+Z side)
        cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
        orthoNeed = glm::vec2(size.x, size.y) * 0.5f * MARGIN;   // must fit the width and height
    } else if (currentView == VIEW_SIDE) {
        cameraPos = centre + glm::vec3(DISTANCE, 0.0f, 0.0f);    // on the right (+X side)
        cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
        orthoNeed = glm::vec2(size.z, size.y) * 0.5f * MARGIN;   // must fit the depth and height
    }

    // NEW: cutaway. The camera is DISTANCE from the centre, so the room's near side is DISTANCE - size/2 away.
    // Moving the near plane past it (plus the scene's cutaway) hides the ceiling / the wall facing the camera.
    float halfDepth = 0.0f, cut = 0.0f;
    if (currentView == VIEW_TOP)   { halfDepth = size.y * 0.5f; cut = scene.viewCutaway.y; }
    if (currentView == VIEW_FRONT) { halfDepth = size.z * 0.5f; cut = scene.viewCutaway.z; }
    if (currentView == VIEW_SIDE)  { halfDepth = size.x * 0.5f; cut = scene.viewCutaway.x; }
    orthoNear = (cut > 0.0f) ? DISTANCE - halfDepth + cut : NEAR_PLANE;
}

const char* viewName() {
    if (currentView == VIEW_TOP)   return "Top view";
    if (currentView == VIEW_FRONT) return "Front view";
    if (currentView == VIEW_SIDE)  return "Side view";
    return (cameraMode == FIRST_PERSON) ? "First person" : "Third person";   // normal view: say which camera
}

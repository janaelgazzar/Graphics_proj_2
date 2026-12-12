#include "CameraViews.h"
#include "Camera.h"
#include "Config.h"                

ViewMode currentView = VIEW_NORMAL; //enum lel prespectives

void setView(ViewMode view) { //stores the current view
    currentView = view;        
}

void pressPerspective() {
    if (currentView != VIEW_NORMAL)//when you press p and you are not in normal it takes u back to normal
        currentView = VIEW_NORMAL;
    else
        toggleCameraMode();//sawps 1st and 3rd person
}

void applyCameraView(const Scene& scene) { //called after updateCamera()
    if (currentView == VIEW_NORMAL) return; //bec updateCamera() is set to normal
    //otherwise,override the camera position and target

    glm::vec3 centre = (scene.sceneMin + scene.sceneMax) * 0.5f;//middle of the room
    glm::vec3 size = scene.sceneMax - scene.sceneMin;
    const float DISTANCE = 40.0f;//the camera floats 40m mn el centre
    const float MARGIN = 1.1f;//10% extra space around the room 3ashan el edges mayeb2ash fehom clipping

    useOrtho = true;
    cameraTarget = centre;//cam always looks at the centre

    if (currentView == VIEW_TOP) {
        cameraPos = centre + glm::vec3(0.0f, DISTANCE, 0.0f);
        cameraUp = glm::vec3(0.0f, 0.0f, -1.0f);//looking down
        orthoNeed = glm::vec2(size.x, size.z) * 0.5f * MARGIN;//must fit the room's width and depth
    } else if (currentView == VIEW_FRONT) {
        cameraPos = centre + glm::vec3(0.0f, 0.0f, DISTANCE);
        cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);//looking straight at the front
        orthoNeed = glm::vec2(size.x, size.y) * 0.5f * MARGIN;   
    } else if (currentView == VIEW_SIDE) {
        cameraPos = centre + glm::vec3(DISTANCE, 0.0f, 0.0f);
        cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);//looking straight at the side
        orthoNeed = glm::vec2(size.z, size.y) * 0.5f * MARGIN;
    }

    //to be able to see the whole room, we need to move the near plane back a bit otherwise the camera will clip through the floor or walls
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
    return (cameraMode == FIRST_PERSON) ? "First person" : "Third person";  
}

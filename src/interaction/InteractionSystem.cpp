// InteractionSystem.cpp
// FROM: Lab 3 / Project 1 (a one-shot key press: keyPressed(E) fires once per press)
// NEW: the flow candidate -> E -> animation + camera flight -> reset + camera back
#include "InteractionSystem.h"
#include "Interactable.h"
#include "CameraTransition.h"
#include "CameraViews.h"
#include "Input.h"
#include "Config.h"
#include "Sound.h"

int candidateInteractable = -1;
int activeInteractable = -1;

bool interactionBusy() {
    return activeInteractable != -1;
}

bool chartOpen(const Scene& scene) {
    if (activeInteractable == -1 || activeInteractable >= (int)scene.interactables.size()) return false;
    const Interactable& it = scene.interactables[activeInteractable];
    return it.showsChart && it.anim.playing && camPhase == CAM_HOLDING;
}

void updateInteractions(float dt, Scene& scene) {
    if (activeInteractable == -1) {                              // ---- nothing playing: look for a candidate ----
        candidateInteractable = -1;
        float best = 1e9f;                                       // closest distance so far (start huge)
        for (int i = 0; i < (int)scene.interactables.size(); i++) {
            Interactable& it = scene.interactables[i];
            if (it.objectIndex >= (int)scene.objects.size()) continue;   // safety: bad index
            SceneObject& obj = scene.objects[it.objectIndex];
            if (canInteract(it, obj) && distanceToPlayer(obj) < best) {  // in range AND in view, and closer
                best = distanceToPlayer(obj);
                candidateInteractable = i;                               // remember the closest one
            }
        }
        if (keyPressed(KEY_INTERACT) && candidateInteractable != -1) {   // E only works with a candidate
            activeInteractable = candidateInteractable;
            Interactable& it = scene.interactables[activeInteractable];
            startAnimation(it.anim);                             // the object starts moving
            setView(VIEW_NORMAL);                                // leave Top/Front/Side
            startCameraTransition(it.camPos, it.camTarget);      // camera flies to the object's spot
            playSoundEffect(it.sound);                           // this object's own sound (default: SOUND_INTERACT)
        }
        return;                                                  // E outside range: nothing happens
    }

    // ---- an interaction is playing ----
    Interactable& it = scene.interactables[activeInteractable];
    SceneObject& obj = scene.objects[it.objectIndex];
    updateAnimation(it.anim, obj, dt);                           // animate while the camera flies and holds
    if (it.showsChart && camPhase == CAM_HOLDING && keyPressed(KEY_INTERACT))
        it.anim.playing = false;                                 // NEW: E again closes the chart (then the camera flies back)

    // NEW: the camera starts flying back as soon as the object starts going back (not after it has finished),
    // so there is no pause at the end
    if (animComingBack(it.anim) && camPhase == CAM_HOLDING)
        returnCamera();
    if (!it.anim.playing)
        resetObject(obj);                                        // back to its initial state (required)
    if (!it.anim.playing && camPhase == CAM_IDLE)                // camera is home again
        activeInteractable = -1;                                 // normal navigation
}

void cancelInteraction(Scene& scene) {
    if (activeInteractable != -1) {
        Interactable& it = scene.interactables[activeInteractable];
        it.anim.playing = false;                                 // stop the animation
        resetObject(scene.objects[it.objectIndex]);              // object back to normal
    }
    activeInteractable = -1;
    candidateInteractable = -1;
    cancelCameraTransition();                                    // camera back at once
}

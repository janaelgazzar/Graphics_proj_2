#include "InteractionSystem.h"
#include "Interactable.h"
#include "CameraTransition.h"//cam flight
#include "CameraViews.h"//setView
#include "Input.h"//keyPressed
#include "Config.h"//KEY_INTERACT = E
#include "Sound.h"
//flow: candidate -> E -> animation + cam flies there -> reset + cam back

int candidateInteractable = -1;//-1 = mafeesh object near
int activeInteractable = -1;//-1 = mafeesh interaction playing

bool interactionBusy() {
    return activeInteractable != -1;//busy law fi wa7ed playing
}

bool chartOpen(const Scene& scene) {//scene = el room
    if (activeInteractable == -1 || activeInteractable >= (int)scene.interactables.size()) return false;//nothing playing or bad index
    const Interactable& it = scene.interactables[activeInteractable];//el playing one
    return it.showsChart && it.anim.playing && camPhase == CAM_HOLDING;//board + still playing + cam arrived
}

void updateInteractions(float dt, Scene& scene) {//dt = sec since last frame, scene = el room
    if (activeInteractable == -1) {                              //nothing playing so look for one
        candidateInteractable = -1;//start with none
        float best = 1e9f;                                       //closest distance so far. start huge
        for (int i = 0; i < (int)scene.interactables.size(); i++) {//loop 3ala kol interactable
            Interactable& it = scene.interactables[i];
            if (it.objectIndex >= (int)scene.objects.size()) continue;   //safety: bad index skip
            SceneObject& obj = scene.objects[it.objectIndex];//its object
            if (canInteract(it, obj) && distanceToPlayer(obj) < best) {  //in range we in view we closer
                best = distanceToPlayer(obj);//new closest
                candidateInteractable = i;                               //remember it
            }
        }
        if (keyPressed(KEY_INTERACT) && candidateInteractable != -1) {   //E works bas law fi candidate
            activeInteractable = candidateInteractable;//now playing
            Interactable& it = scene.interactables[activeInteractable];
            startAnimation(it.anim);                             //object starts moving
            setView(VIEW_NORMAL);                                //leave top/front/side
            startCameraTransition(it.camPos, it.camTarget);      //cam flies lel object spot
            playSoundEffect(it.sound);                           //el object's own sound
        }
        return;                                                  //E far away = nothing happens
    }

    //interaction playing
    Interactable& it = scene.interactables[activeInteractable];//el playing one
    SceneObject& obj = scene.objects[it.objectIndex];//its object
    updateAnimation(it.anim, obj, dt);                           //move el object while cam flies we holds
    if (it.showsChart && camPhase == CAM_HOLDING && keyPressed(KEY_INTERACT))//chart open we E pressed again
        it.anim.playing = false;                                 //close el chart then cam flies back

    //cam flies back as soon as el object starts going back so no pause at the end
    if (animComingBack(it.anim) && camPhase == CAM_HOLDING)
        returnCamera();
    if (!it.anim.playing)//animation done
        resetObject(obj);                                        //back to its start state (required)
    if (!it.anim.playing && camPhase == CAM_IDLE)                //cam back home
        activeInteractable = -1;                                 //normal walking again
}

void cancelInteraction(Scene& scene) {//scene = el room we are leaving
    if (activeInteractable != -1) {//fi wa7ed playing
        Interactable& it = scene.interactables[activeInteractable];
        it.anim.playing = false;                                 //stop el animation
        resetObject(scene.objects[it.objectIndex]);              //object back to normal
    }
    activeInteractable = -1;//nothing playing
    candidateInteractable = -1;//no candidate
    cancelCameraTransition();                                    //cam back at once
}

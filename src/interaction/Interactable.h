#pragma once
// Interactable.h: one interactive object with its OWN range, viewing angle, camera spot and animation
#include <string>
#include <glm/glm.hpp>
#include "SceneObject.h"
#include "Animations.h"
#include "Sound.h"                // SoundID: each object can have its own sound

struct Interactable {
    int objectIndex = 0;          // which object in scene.objects (an index, so it stays valid if the list grows)
    float range = 3.0f;           // how close the player must be (units)
    float maxAngleDeg = 30.0f;    // how far off-centre the object may be in the player's view (degrees)
    glm::vec3 camPos;             // where the camera flies to
    glm::vec3 camTarget;          // what the camera looks at there
    Animation anim;               // what happens to the object
    std::string name;             // NEW: shown in the prompt ("Press E: Trash can")
    bool showsChart = false;      // NEW: true = show the operation chart while the camera is there; E closes it
    SoundID sound = SOUND_INTERACT;   // NEW: sound played on E (normal interact sound unless a scene changes it)
};

// cameraOffset = where the camera goes, measured from the object's centre (e.g. (0, 1, 2.5) = above and in front)
Interactable makeInteractable(int objectIndex, const SceneObject& obj, float range, float maxAngleDeg,
                              glm::vec3 cameraOffset, Animation anim, const std::string& name);
glm::vec3 objectCentre(const SceneObject& obj);                    // middle of the object (from its bounding box)
float distanceToPlayer(const SceneObject& obj);                    // distance on the floor (ignores height)
bool canInteract(const Interactable& it, const SceneObject& obj);  // close enough AND facing it?

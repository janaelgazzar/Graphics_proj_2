// Interactable.cpp
// FROM: Lab 5 5_3_light_casters_spot.cpp / 6_multiple_lights.cpp spotlight
//       (theta = dot(lightDir, spotDir), inside the cone when theta > cutOff = cos(radians(angle))).
//       Here the "spotlight" is the player's view and the object must be inside its cone.
// NEW: the distance check, camera spot from the object's centre
#include <cmath>
#include "Interactable.h"
#include "Player.h"

glm::vec3 objectCentre(const SceneObject& obj) {
    if (!obj.model) return obj.startPosition;                                  // no model: just its position
    glm::vec3 middle = (obj.model->boxMin + obj.model->boxMax) * 0.5f;        // middle of the bounding box (model space)
    return obj.startPosition + middle * obj.startScale;                        // moved and scaled into the world
}

Interactable makeInteractable(int objectIndex, const SceneObject& obj, float range, float maxAngleDeg,
                              glm::vec3 cameraOffset, Animation anim, const std::string& name) {
    Interactable it;
    it.objectIndex = objectIndex;
    it.range = range;
    it.maxAngleDeg = maxAngleDeg;
    it.camTarget = objectCentre(obj);                 // the camera looks at the middle of the object
    if (anim.type == ANIM_LIFT)                       // NEW: a lifted object: look at where it will be held instead
        it.camTarget += anim.direction * anim.amount;
    it.camPos = it.camTarget + cameraOffset;          // from this spot (close, so the object fills most of the view)
    it.anim = anim;
    it.name = name;
    return it;
}

float distanceToPlayer(const SceneObject& obj) {
    glm::vec3 toObj = obj.startPosition - player.position;   // from the player to the object
    toObj.y = 0.0f;                                          // only on the floor
    return glm::length(toObj);
}

bool canInteract(const Interactable& it, const SceneObject& obj) {
    float distance = distanceToPlayer(obj);
    if (distance > it.range) return false;                   // too far: E does nothing

    if (distance < 0.001f) return true;                      // standing on it: can't compute a direction, allow it
    glm::vec3 toObj = obj.startPosition - player.position;
    toObj.y = 0.0f;
    float cosAngle = glm::dot(playerFront(), toObj / distance);       // like Lab 5 theta: 1 = straight ahead
    return cosAngle >= std::cos(glm::radians(it.maxAngleDeg));        // inside the cone (theta > cutOff)
}

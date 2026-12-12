#include <cmath>
#include "Interactable.h"
#include "Player.h"//player position we facing direction
//angle check zay lab 5 spotlight: my view is el spotlight we el object lazem yekoon gowa el cone

glm::vec3 objectCentre(const SceneObject& obj) {//obj = el object we want its middle
    if (!obj.model) return obj.startPosition;                                  //no model so just its pos
    glm::vec3 middle = (obj.model->boxMin + obj.model->boxMax) * 0.5f;        //middle of el box (min+max)/2 in model space
    return obj.startPosition + middle * obj.startScale;                        //scale it we move it into el world
}

//objectIndex = which object, obj = el object, range = max distance, maxAngleDeg = max angle
//cameraOffset = cam men el center, anim = el animation, name = prompt text
Interactable makeInteractable(int objectIndex, const SceneObject& obj, float range, float maxAngleDeg,
                              glm::vec3 cameraOffset, Animation anim, const std::string& name) {
    Interactable it;//empty one we fill it
    it.objectIndex = objectIndex;
    it.range = range;
    it.maxAngleDeg = maxAngleDeg;
    it.camTarget = objectCentre(obj);                 //cam looks at el middle of el object
    if (anim.type == ANIM_LIFT)                       //lifted object: look where it will be held
        it.camTarget += anim.direction * anim.amount;//direction * distance = el held spot
    it.camPos = it.camTarget + cameraOffset;          //cam stands at target + offset
    it.anim = anim;
    it.name = name;
    return it;//give it back lel scene
}

float distanceToPlayer(const SceneObject& obj) {//obj = el object
    glm::vec3 toObj = obj.startPosition - player.position;   //arrow men el player lel object
    toObj.y = 0.0f;                                          //floor bas so height doesnt count
    return glm::length(toObj);//length of el arrow = distance
}

bool canInteract(const Interactable& it, const SceneObject& obj) {//it = el interactable (range + angle), obj = its object
    float distance = distanceToPlayer(obj);
    if (distance > it.range) return false;                   //too far so E does nothing

    if (distance < 0.001f) return true;                      //standing on it, no direction to check so allow
    glm::vec3 toObj = obj.startPosition - player.position;//arrow lel object
    toObj.y = 0.0f;//floor bas
    float cosAngle = glm::dot(playerFront(), toObj / distance);       //dot of 2 length 1 arrows = cos of el angle between them. 1 = straight odamy
    return cosAngle >= std::cos(glm::radians(it.maxAngleDeg));        //gowa el cone law cos bigger (angle smaller). zay lab 5 theta > cutOff
}

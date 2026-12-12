#pragma once
//one object you can interact with. kol wa7ed leeh its own range, angle, cam spot we animation
#include <string>
#include <glm/glm.hpp>
#include "SceneObject.h"
#include "Animations.h"
#include "Sound.h"                //SoundID so kol object can have its own sound

struct Interactable {
    int objectIndex = 0;          //number of el object fel scene.objects list (index msh pointer so it stays valid law el list kebret)
    float range = 3.0f;           //how close el player lazem yekoon (metres)
    float maxAngleDeg = 30.0f;    //how far men el middle of my view el object can be (degrees)
    glm::vec3 camPos;             //cam beteroo7 fein
    glm::vec3 camTarget;          //cam btbos 3ala eh hnak
    Animation anim;               //eh ely by7sal lel object
    std::string name;             //name fel prompt "Press E: Wheelchair"
    bool showsChart = false;      //true = notice board shows el operation chart we E closes it
    SoundID sound = SOUND_INTERACT;   //sound on E. default interact sound unless el scene changes it
};

//objectIndex = which object, obj = el object itself, range = max distance, maxAngleDeg = max angle men el view
//cameraOffset = cam pos men el object center e.g. (0,1,2.5) = fo2 we odam, anim = el animation, name = prompt text
Interactable makeInteractable(int objectIndex, const SceneObject& obj, float range, float maxAngleDeg,
                              glm::vec3 cameraOffset, Animation anim, const std::string& name);
glm::vec3 objectCentre(const SceneObject& obj);                    //middle of el object men its box. obj = el object
float distanceToPlayer(const SceneObject& obj);                    //distance on el floor bas (ignores height). obj = el object
bool canInteract(const Interactable& it, const SceneObject& obj);  //close enough AND facing it? it = el interactable, obj = its object

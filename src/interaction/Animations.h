#pragma once
// Animations.h: the 4 animation types an interaction can play (the project requires more than one type)
#include <glm/glm.hpp>
#include "SceneObject.h"

enum AnimType { ANIM_ROTATE, ANIM_TRANSLATE, ANIM_SCALE, ANIM_COLOR };

struct Animation {
    AnimType type = ANIM_ROTATE;
    float amount = 90.0f;                         // ROTATE: degrees per second, TRANSLATE: distance, SCALE: how much bigger
    glm::vec3 direction = glm::vec3(0, 1, 0);     // TRANSLATE: which way it moves
    glm::vec3 color = glm::vec3(1, 0, 0);         // COLOR: colour it fades to
    float duration = 3.0f;                        // seconds it plays
    float time = 0.0f;                            // seconds played so far
    bool playing = false;
};

// easy ways to make each type
Animation rotateAnim(float degreesPerSecond);                 // spins around Y
Animation moveAnim(glm::vec3 direction, float distance);      // slides away and back
Animation scaleAnim(float extraSize);                         // grows and shrinks (0.3 = up to 30% bigger)
Animation colorAnim(glm::vec3 color);                         // fades to a colour and back

void startAnimation(Animation& anim);                                  // play from the beginning
void updateAnimation(Animation& anim, SceneObject& obj, float dt);     // move the object a bit (time-based)

#pragma once
// Animations.h: the 4 animation types an interaction can play (the project requires more than one type)
#include <glm/glm.hpp>
#include "SceneObject.h"

enum AnimType { ANIM_ROTATE, ANIM_TRANSLATE, ANIM_SCALE, ANIM_COLOR, ANIM_SWING, ANIM_LIFT, ANIM_SCREEN_ALARM, ANIM_HOLD };

struct Animation {
    AnimType type = ANIM_ROTATE;
    float amount = 90.0f;                         // ROTATE: degrees per second, TRANSLATE: distance, SCALE: how much bigger, SWING: max degrees
    glm::vec3 direction = glm::vec3(0, 1, 0);     // TRANSLATE: which way it moves, SWING: the axis it turns around
    glm::vec3 color = glm::vec3(1, 0, 0);         // COLOR: colour it fades to
    float swing = 0.0f;                           // NEW: LIFT: how many degrees it turns left/right while held
    float duration = 1.8f;                        // seconds it plays (0.45 s out, 0.9 s hold, 0.45 s back)
    float time = 0.0f;                            // seconds played so far
    bool playing = false;
};

// easy ways to make each type
Animation rotateAnim(float degreesPerSecond);                 // spins around Y
Animation moveAnim(glm::vec3 direction, float distance);      // slides away and back
Animation scaleAnim(float extraSize);                         // grows and shrinks (0.3 = up to 30% bigger)
Animation colorAnim(glm::vec3 color);                         // fades to a colour and back
Animation swingAnim(float maxDegrees, glm::vec3 axis = glm::vec3(0, 1, 0));   // NEW: turns to maxDegrees and back (doors, lids)
Animation liftAnim(glm::vec3 direction, float distance, float swingDegrees);    // NEW: picked up, turned a bit while held, put back
Animation holdAnim();                                         // NEW: nothing moves; it plays until something stops it (the notice board)
Animation screenAlarmAnim(glm::vec3 color);                   // NEW: only the screens blink in a colour (alarm)

const float ANIM_RAMP = 0.45f;                                // NEW: seconds to go out (and to come back)
bool animComingBack(const Animation& anim);                   // NEW: true once the object starts going back (or has stopped)
void startAnimation(Animation& anim);                                  // play from the beginning
void updateAnimation(Animation& anim, SceneObject& obj, float dt);     // move the object a bit (time-based)

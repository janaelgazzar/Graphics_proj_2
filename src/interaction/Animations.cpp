// Animations.cpp
// FROM: Lab 2 main.cpp render loop (offsetX = sin(t) for translate, glm::rotate, pulse = 0.75 + 0.25*sin(2t) for scale,
//       r/g/b = sin(t) sent to u_Tint for colour). Same ideas, on a 3D object's extras instead of a 2D triangle.
// NEW: 0.5 - 0.5*cos(t) instead of sin(t), so every animation starts at 0 (no jump on the first frame)
#include <cmath>
#include "Animations.h"
#include <glm/glm.hpp>            // glm::clamp, glm::min

Animation rotateAnim(float degreesPerSecond) {
    Animation a;
    a.type = ANIM_ROTATE;
    a.amount = degreesPerSecond;
    return a;
}

Animation moveAnim(glm::vec3 direction, float distance) {
    Animation a;
    a.type = ANIM_TRANSLATE;
    a.direction = glm::normalize(direction);      // length 1, so distance alone sets how far
    a.amount = distance;
    return a;
}

Animation scaleAnim(float extraSize) {
    Animation a;
    a.type = ANIM_SCALE;
    a.amount = extraSize;
    return a;
}

Animation colorAnim(glm::vec3 color) {
    Animation a;
    a.type = ANIM_COLOR;
    a.color = color;
    return a;
}

// NEW: like rotateAnim, but it opens to a fixed angle and closes again instead of spinning (for doors,
// whose model pivot is on the hinge so turning around Y swings them)
// The axis is (0,1,0) for doors and chairs (turn around Y) or (0,0,1) for a lid hinged along Z.
Animation swingAnim(float maxDegrees, glm::vec3 axis) {
    Animation a;
    a.type = ANIM_SWING;
    a.amount = maxDegrees;
    a.direction = axis;                           // which of x / y / z it turns around
    return a;
}

// NEW: like moveAnim, but while it is held up it also turns a little left and right (like looking at it in your hand)
Animation liftAnim(glm::vec3 direction, float distance, float swingDegrees) {
    Animation a;
    a.type = ANIM_LIFT;
    a.direction = glm::normalize(direction);
    a.amount = distance;
    a.swing = swingDegrees;
    return a;
}

// NEW: nothing moves, it just keeps "playing" (so the camera stays at the object) until it is stopped.
// Used by the notice board: the chart stays open until E is pressed again.
Animation holdAnim() {
    Animation a;
    a.type = ANIM_HOLD;
    a.duration = 1.0e6f;                          // practically forever; InteractionSystem stops it on E
    return a;
}

// NEW: like colorAnim, but only the screens change colour (screenTint), and they blink on/off like an alarm
Animation screenAlarmAnim(glm::vec3 color) {
    Animation a;
    a.type = ANIM_SCREEN_ALARM;
    a.color = color;
    return a;
}

bool animComingBack(const Animation& anim) {
    return !anim.playing || anim.time >= anim.duration - ANIM_RAMP;
}

void startAnimation(Animation& anim) {
    anim.time = 0.0f;                             // from the beginning
    anim.playing = true;
}

void updateAnimation(Animation& anim, SceneObject& obj, float dt) {
    if (!anim.playing) return;
    anim.time += dt;                              // time-based
    float t = anim.time;
    // NEW: "go, hold, come back": 0 -> 1 in the first 0.8 s, stays at 1, back to 0 in the last 0.8 s,
    // so a lid or door stays open long enough to see it. smoothstep makes it start and stop gently.
    float ramp = glm::clamp(glm::min(t, anim.duration - t) / ANIM_RAMP, 0.0f, 1.0f);   // ANIM_RAMP s to go and to come back
    float wave = ramp * ramp * (3.0f - 2.0f * ramp);

    if (anim.type == ANIM_ROTATE)
        obj.extraRotation.y = anim.amount * t;                        // keeps spinning (Lab 2 glm::rotate over time)
    else if (anim.type == ANIM_TRANSLATE)
        obj.offset = anim.direction * (anim.amount * wave);           // slides out and back (Lab 2 offsetX)
    else if (anim.type == ANIM_SCALE)
        obj.extraScale = 1.0f + anim.amount * wave;                   // grows and shrinks (Lab 2 pulse)
    else if (anim.type == ANIM_COLOR)
        obj.tint = glm::mix(glm::vec3(1.0f), anim.color, wave);       // white -> colour -> white (Lab 2 u_Tint)
    else if (anim.type == ANIM_SWING)
        obj.extraRotation = anim.direction * (anim.amount * wave);   // NEW: opens to amount degrees, then closes
    else if (anim.type == ANIM_LIFT) {                                // NEW: lifted, turned a bit while held, put back
        obj.offset = anim.direction * (anim.amount * wave);
        obj.extraRotation.y = anim.swing * std::sin(t * 3.0f) * wave;
    }
    else if (anim.type == ANIM_SCREEN_ALARM) {                        // NEW: screens blink red ~2.5 times a second
        float blink = (std::sin(t * 2.0f * 3.14159f * 2.5f) > 0.0f) ? 1.0f : 0.0f;   // on/off
        obj.screenTint = glm::mix(glm::vec3(1.0f), anim.color, wave * blink);
    }

    if (anim.time >= anim.duration)               // played long enough
        anim.playing = false;                     // InteractionSystem then resets the object
}

// Animations.cpp
// FROM: Lab 2 main.cpp render loop (offsetX = sin(t) for translate, glm::rotate, pulse = 0.75 + 0.25*sin(2t) for scale,
//       r/g/b = sin(t) sent to u_Tint for colour). Same ideas, on a 3D object's extras instead of a 2D triangle.
// NEW: 0.5 - 0.5*cos(t) instead of sin(t), so every animation starts at 0 (no jump on the first frame)
#include <cmath>
#include "Animations.h"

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

void startAnimation(Animation& anim) {
    anim.time = 0.0f;                             // from the beginning
    anim.playing = true;
}

void updateAnimation(Animation& anim, SceneObject& obj, float dt) {
    if (!anim.playing) return;
    anim.time += dt;                              // time-based
    float t = anim.time;
    float wave = 0.5f - 0.5f * std::cos(t * 2.0f);   // goes 0 -> 1 -> 0 -> 1 ... smoothly, starting at 0

    if (anim.type == ANIM_ROTATE)
        obj.extraRotation.y = anim.amount * t;                        // keeps spinning (Lab 2 glm::rotate over time)
    else if (anim.type == ANIM_TRANSLATE)
        obj.offset = anim.direction * (anim.amount * wave);           // slides out and back (Lab 2 offsetX)
    else if (anim.type == ANIM_SCALE)
        obj.extraScale = 1.0f + anim.amount * wave;                   // grows and shrinks (Lab 2 pulse)
    else if (anim.type == ANIM_COLOR)
        obj.tint = glm::mix(glm::vec3(1.0f), anim.color, wave);       // white -> colour -> white (Lab 2 u_Tint)

    if (anim.time >= anim.duration)               // played long enough
        anim.playing = false;                     // InteractionSystem then resets the object
}

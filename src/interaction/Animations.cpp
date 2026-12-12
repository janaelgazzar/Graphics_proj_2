#include <cmath>
#include "Animations.h"
#include <glm/glm.hpp>            //glm::clamp, glm::min
//same ideas as lab 2 (sin for move, rotate, pulse for scale, tint for colour) bas 3ala a 3d object

Animation rotateAnim(float degreesPerSecond) {//degreesPerSecond = spin speed
    Animation a;//new animation with el default values
    a.type = ANIM_ROTATE;
    a.amount = degreesPerSecond;
    return a;
}

Animation moveAnim(glm::vec3 direction, float distance) {//direction = which way, distance = how far
    Animation a;
    a.type = ANIM_TRANSLATE;
    a.direction = glm::normalize(direction);      //length 1 so distance bas decides how far
    a.amount = distance;
    return a;
}

Animation scaleAnim(float extraSize) {//extraSize = how much bigger (0.35 = 35%)
    Animation a;
    a.type = ANIM_SCALE;
    a.amount = extraSize;
    return a;
}

Animation colorAnim(glm::vec3 color) {//color = colour to fade to
    Animation a;
    a.type = ANIM_COLOR;
    a.color = color;
    return a;
}

//zay rotate bas opens to a fixed angle we closes instead of spinning (doors, pivot 3and el hinge)
//axis (0,1,0) lel doors we chairs, (0,0,1) for a lid along z
Animation swingAnim(float maxDegrees, glm::vec3 axis) {//maxDegrees = how far it opens, axis = turns around eh
    Animation a;
    a.type = ANIM_SWING;
    a.amount = maxDegrees;
    a.direction = axis;                           //x, y or z it turns around
    return a;
}

//zay move bas while held it turns shwaya left we right (like looking at it in your hand)
Animation liftAnim(glm::vec3 direction, float distance, float swingDegrees) {//direction = lift which way, distance = how high, swingDegrees = turn amount
    Animation a;
    a.type = ANIM_LIFT;
    a.direction = glm::normalize(direction);//length 1
    a.amount = distance;
    a.swing = swingDegrees;
    return a;
}

//nothing moves, it keeps playing so el cam stays at el object le7ad it is stopped
//notice board: el chart stays open le7ad E pressed again
Animation holdAnim() {
    Animation a;
    a.type = ANIM_HOLD;
    a.duration = 1.0e6f;                          //basically forever. InteractionSystem stops it on E
    return a;
}

//zay colorAnim bas el screens bas change colour (screenTint) we blink on/off like an alarm
Animation screenAlarmAnim(glm::vec3 color) {//color = blink colour
    Animation a;
    a.type = ANIM_SCREEN_ALARM;
    a.color = color;
    return a;
}

bool animComingBack(const Animation& anim) {//anim = el animation
    return !anim.playing || anim.time >= anim.duration - ANIM_RAMP;//stopped or fel a5er 0.45 sec (going back)
}

void startAnimation(Animation& anim) {//anim = el animation to start
    anim.time = 0.0f;                             //men el awel
    anim.playing = true;//start
}

void updateAnimation(Animation& anim, SceneObject& obj, float dt) {//anim = el animation, obj = el object it moves, dt = sec since last frame
    if (!anim.playing) return;//not playing do nothing
    anim.time += dt;                              //time based so same speed 3ala kol pc
    float t = anim.time;//short name
    //go, hold, come back: 0 -> 1 fel awel 0.45 sec, stays 1, back to 0 fel a5er 0.45 sec
    //min(t, duration - t) = time men el nearest end, / ramp then clamp between 0 and 1
    float ramp = glm::clamp(glm::min(t, anim.duration - t) / ANIM_RAMP, 0.0f, 1.0f);
    float wave = ramp * ramp * (3.0f - 2.0f * ramp);//smoothstep: starts we stops gently

    if (anim.type == ANIM_ROTATE)
        obj.extraRotation.y = anim.amount * t;                        //keeps spinning. speed * time = angle
    else if (anim.type == ANIM_TRANSLATE)
        obj.offset = anim.direction * (anim.amount * wave);           //slides out we back
    else if (anim.type == ANIM_SCALE)
        obj.extraScale = 1.0f + anim.amount * wave;                   //grows we shrinks. 1 = normal size
    else if (anim.type == ANIM_COLOR)
        obj.tint = glm::mix(glm::vec3(1.0f), anim.color, wave);       //white (no change) -> colour -> white
    else if (anim.type == ANIM_SWING)
        obj.extraRotation = anim.direction * (anim.amount * wave);   //opens to amount deg then closes
    else if (anim.type == ANIM_LIFT) {                                //lifted, turns a bit, put back
        obj.offset = anim.direction * (anim.amount * wave);//goes up
        obj.extraRotation.y = anim.swing * std::sin(t * 3.0f) * wave;//turns left we right while held
    }
    else if (anim.type == ANIM_SCREEN_ALARM) {                        //screens blink ~2.5 times a sec
        float blink = (std::sin(t * 2.0f * 3.14159f * 2.5f) > 0.0f) ? 1.0f : 0.0f;   //sin positive = on, negative = off
        obj.screenTint = glm::mix(glm::vec3(1.0f), anim.color, wave * blink);//screen colour bas
    }

    if (anim.time >= anim.duration)               //played enough
        anim.playing = false;                     //stop. InteractionSystem then resets el object
}

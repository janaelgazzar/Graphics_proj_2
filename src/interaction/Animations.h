#pragma once
//el animation types an interaction can play (project needs more than 1 type)
#include <glm/glm.hpp>
#include "SceneObject.h"

enum AnimType { ANIM_ROTATE, ANIM_TRANSLATE, ANIM_SCALE, ANIM_COLOR, ANIM_SWING, ANIM_LIFT, ANIM_SCREEN_ALARM, ANIM_HOLD };//kol type of movement

struct Animation {
    AnimType type = ANIM_ROTATE;//which type
    float amount = 90.0f;                         //rotate: deg per sec, translate: distance, scale: how much bigger, swing: max deg
    glm::vec3 direction = glm::vec3(0, 1, 0);     //translate: which way it moves, swing: el axis it turns around
    glm::vec3 color = glm::vec3(1, 0, 0);         //color: el colour it fades to
    float swing = 0.0f;                           //lift: how many deg it turns left/right while held
    float duration = 1.8f;                        //total sec (0.45 out, 0.9 hold, 0.45 back)
    float time = 0.0f;                            //sec played so far
    bool playing = false;//sha8al wala la2
};

//easy functions to make kol type
Animation rotateAnim(float degreesPerSecond);                 //spins around y. degreesPerSecond = speed
Animation moveAnim(glm::vec3 direction, float distance);      //slides away we back. direction = which way, distance = how far (metres)
Animation scaleAnim(float extraSize);                         //grows we shrinks. extraSize 0.3 = up to 30% bigger
Animation colorAnim(glm::vec3 color);                         //fades to a colour we back. color = el colour (>1 = glowing)
Animation swingAnim(float maxDegrees, glm::vec3 axis = glm::vec3(0, 1, 0));   //turns to maxDegrees we back (doors). axis = turns around which axis, default y
Animation liftAnim(glm::vec3 direction, float distance, float swingDegrees);    //picked up, turns a bit while held, put back. swingDegrees = how much it turns
Animation holdAnim();                                         //nothing moves. plays le7ad something stops it (notice board)
Animation screenAlarmAnim(glm::vec3 color);                   //el screens bas blink in a colour (alarm). color = blink colour

const float ANIM_RAMP = 0.45f;                                //sec to go out (we to come back)
bool animComingBack(const Animation& anim);                   //true once el object starts going back (or stopped). anim = el animation
void startAnimation(Animation& anim);                                  //play men el awel. anim = el animation
void updateAnimation(Animation& anim, SceneObject& obj, float dt);     //move el object a bit kol frame. anim = el animation, obj = el object it moves, dt = sec since last frame

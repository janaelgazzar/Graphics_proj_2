// HorrorMode.cpp
// FROM: Lab 4 (the camera eye in lookAt: here a small shake offset is added to it)
// FROM: Lab 5 3_materials.cpp (light colour changing over time with sin(glfwGetTime() * speed))
// FROM: Lab 2 (object transforms changing over time with sin(t))
// NEW: the exact numbers, the flicker formula, applying it to a copy of the lights
#include <cmath>
#include "HorrorMode.h"
#include "Camera.h"
#include "SceneManager.h"
#include "Sound.h"

bool horrorOn = false;
static float horrorTime = 0.0f;                   // seconds since horror was turned on

void toggleHorror() {
    horrorOn = !horrorOn;                         // on <-> off
    horrorTime = 0.0f;
    setHorrorMusic(horrorOn);                     // swap background music: horror_bg on, hospital_bg off
    if (!horrorOn) {                              // turned off: everything back to normal
        shakeOffset = glm::vec3(0.0f);            // camera stops shaking
        for (Scene& s : scenes)                   // both rooms
            for (SceneObject& obj : s.objects)
                resetObject(obj);                 // objects back to their start state
        // the lights need no reset: horror only ever changes a copy of them (see applyHorrorToLights)
    }
}

void updateHorror(float dt, Scene& scene) {
    if (!horrorOn) return;
    horrorTime += dt;                             // time-based
    float t = horrorTime;

    // 1) CAMERA: fast small waves on x, y, z = shaking (added to the lookAt eye in Camera.cpp)
    shakeOffset = glm::vec3(std::sin(t * 25.0f) * 0.03f,
                            std::cos(t * 31.0f) * 0.02f,
                            std::sin(t * 17.0f) * 0.02f);

    // 3) OBJECTS: every object slowly sways, tilts and bobs on its own (i makes each one move differently)
    for (int i = 0; i < (int)scene.objects.size(); i++) {
        SceneObject& obj = scene.objects[i];
        if (obj.fixedInPlace) continue;                                            // the room's walls stay put
        obj.extraRotation.y = 8.0f * std::sin(t * 0.7f + i);                       // turns a little left and right
        obj.extraRotation.z = 2.0f * std::sin(t * 1.1f + i * 2.0f);                // tilts
        obj.offset.y = 0.08f * (0.5f - 0.5f * std::cos(t * 1.3f + i));            // floats up a bit and back down
    }
}

void applyHorrorToLights(SceneLights& L) {
    float t = horrorTime;
    glm::vec3 red = glm::vec3(1.0f, 0.25f, 0.2f);                                  // colour filter: keeps mostly red

    // 2) LIGHTS
    // flicker: mostly between 25% and 100%, and sometimes almost off (when the slow wave is low)
    float flicker = 0.25f + 0.75f * std::abs(std::sin(t * 13.0f));
    if (std::sin(t * 3.7f) < -0.3f) flicker *= 0.1f;

    L.dir.diffuse *= 0.3f * red;                                                  // moonlight: darker and red
    L.dir.ambient *= red;
    for (int i = 0; i < NR_POINT_LIGHTS; i++) {
        L.points[i].diffuse *= flicker * red;                                     // lamps flicker red
        L.points[i].specular *= flicker;
        L.points[i].position.x += 0.5f * std::sin(t * 0.6f + i);                  // lamps drift creepily
        L.points[i].position.y += 0.4f * std::sin(t * 1.5f + i);
    }
    L.spot.direction += glm::vec3(std::sin(t * 0.9f) * 0.15f,                     // flashlight beam wobbles
                                  std::sin(t * 1.3f) * 0.08f,
                                  std::cos(t * 0.7f) * 0.15f);
    L.spot.diffuse *= 0.6f + 0.4f * std::abs(std::sin(t * 9.0f));                 // and stutters
}

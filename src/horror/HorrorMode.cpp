#include <cmath>
#include "HorrorMode.h"
#include "Camera.h"
#include "SceneManager.h"
#include "Sound.h"

bool horrorOn = false;
static float horrorTime = 0.0f;//seconds since horror was turned on

void toggleHorror() { //when H is pressed
    horrorOn = !horrorOn;
    horrorTime = 0.0f;
    setHorrorMusic(horrorOn);                     
    if (!horrorOn) {
        shakeOffset = glm::vec3(0.0f);//stop shaking
        for (Scene& s : scenes)                  
            for (SceneObject& obj : s.objects)
                resetObject(obj);                
    }
}

void updateHorror(float dt, Scene& scene) {
    if (!horrorOn) return;
    horrorTime += dt;//adds frame time to the total time since horror was turned on
    float t = horrorTime;

    //sin(t × speed) × size (size: how far it moves, speed: how fast it moves)
    //cam
    shakeOffset = glm::vec3(std::sin(t * 25.0f) * 0.03f, //left/right
                            std::cos(t * 31.0f) * 0.02f,//up/down
                            std::sin(t * 17.0f) * 0.02f);//forward/backward
    
    //objects
    for (int i = 0; i < (int)scene.objects.size(); i++) {//loops through all the objects in the room
        SceneObject& obj = scene.objects[i];//reference to the object
        if (obj.fixedInPlace) continue;//for example walls stay put
        obj.extraRotation.y = 8.0f * std::sin(t * 0.7f + i);//left/right
        obj.extraRotation.z = 2.0f * std::sin(t * 1.1f + i * 2.0f);//tilts
        obj.offset.y = 0.08f * (0.5f - 0.5f * std::cos(t * 1.3f + i));//up/down
    }
}

void applyHorrorToLights(SceneLights& L) {
    float t = horrorTime;
    glm::vec3 red = glm::vec3(1.0f, 0.25f, 0.2f);//red tint for the lights

    
    float flicker = 0.25f + 0.75f * std::abs(std::sin(t * 13.0f));//goes 0 -> 1 -> 0 quickly about 4 times a second
    if (std::sin(t * 3.7f) < -0.3f) flicker *= 0.1f;//sometimes the lights go almost out

    L.dir.diffuse *= 0.3f * red;//directional light is dim and red
    L.dir.ambient *= red;//ambient light is red
    for (int i = 0; i < NR_POINT_LIGHTS; i++) {//loops through all the point lights in the room
        L.points[i].diffuse *= flicker * red;//point lights flicker and are red
        L.points[i].specular *= flicker;//point lights flicker but are white
        L.points[i].position.x += 0.5f * std::sin(t * 0.6f + i);//lamps drift left/right
        L.points[i].position.y += 0.4f * std::sin(t * 1.5f + i);//lamps drift up/down
    }
    L.spot.direction += glm::vec3(std::sin(t * 0.9f) * 0.15f,//flashlight beam wobbles
                                  std::sin(t * 1.3f) * 0.08f,
                                  std::cos(t * 0.7f) * 0.15f);
    L.spot.diffuse *= 0.6f + 0.4f * std::abs(std::sin(t * 9.0f));//brightness of the flashlight beam flickers
}

// SceneManager.cpp
// FROM: Project 1 StateManager.cpp (the idea: one "current" value, change it to switch). Not from a lab.
#include "SceneManager.h"
#include "SceneA.h"
#include "SceneB.h"
#include "Player.h"

Scene scenes[2];                // the two rooms
int currentScene = 0;           // start in room A

void initScenes() {
    loadSceneA(scenes[0]);      // fill room A
    loadSceneB(scenes[1]);      // fill room B
    switchScene(0);             // start in room A
}

void switchScene(int index) {
    if (index < 0 || index > 1) return;                       // only 2 rooms
    currentScene = index;                                     // change room
    Scene& s = scenes[index];
    for (SceneObject& obj : s.objects) resetObject(obj);      // objects back to their start state
    placePlayer(s.spawn, s.spawnYaw);                         // player to the room's start point
}

Scene& activeScene() {
    return scenes[currentScene];
}

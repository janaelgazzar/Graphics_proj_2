#include "SceneManager.h"
#include "SceneA.h"//loadSceneA
#include "SceneB.h"//loadSceneB
#include "Player.h"//placePlayer
//same idea as project 1 state manager: one current value, change it to switch

Scene scenes[2];                //el 2 rooms
int currentScene = 0;           //start in room A

void initScenes() {
    loadSceneA(scenes[0]);      //fill room A
    loadSceneB(scenes[1]);      //fill room B
    switchScene(0);             //start in room A
}

void switchScene(int index) {//index = which room 0 or 1
    if (index < 0 || index > 1) return;                       //only 2 rooms ignore others
    currentScene = index;                                     //change room
    Scene& s = scenes[index];//& = el real room msh copy
    for (SceneObject& obj : s.objects) resetObject(obj);      //kol object back to its start
    placePlayer(s.spawn, s.spawnYaw);                         //player lel room start point we facing
}

Scene& activeScene() {
    return scenes[currentScene];//el current room
}

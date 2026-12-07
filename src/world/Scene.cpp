// Scene.cpp: shared drawing code for both rooms
// FROM: Lab 5 6_multiple_lights.cpp render loop (a for loop that draws every object with its own model matrix)
#include "Scene.h"

void drawScene(Scene& scene, Shader& shader) {
    drawGround(scene.ground, shader);                   // floor first
    for (SceneObject& obj : scene.objects)              // then every object, each with its own model matrix
        drawObject(obj, shader);
}

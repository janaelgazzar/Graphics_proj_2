
#include "Scene.h"

void drawScene(Scene& scene, Shader& shader) {
    drawGround(scene.ground, shader);                   // floor first
    for (SceneObject& obj : scene.objects)              // then every object, each with its own model matrix
        drawObject(obj, shader);
}

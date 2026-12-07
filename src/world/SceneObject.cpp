// SceneObject.cpp
// FROM: Lab 2 main.cpp (glm::translate / glm::rotate / glm::scale on a mat4 starting from glm::mat4(1.0f))
// FROM: Model Loading main.cpp + Lab 5 6_multiple_lights.cpp render loop (build "model", setMat4("model", model), then draw)
// NEW: makeObject lifting the model onto the floor, the start values + resetObject, the animation extras
#include <glm/gtc/matrix_transform.hpp>
#include "SceneObject.h"
#include "Texture.h"

SceneObject makeObject(Model* model, glm::vec3 position, float rotationY, float scale, float floorY) {
    SceneObject obj;
    obj.model = model;
    obj.rotation = glm::vec3(0.0f, rotationY, 0.0f);          // most furniture only turns around Y
    obj.scale = glm::vec3(scale);                             // same size on all axes
    obj.position = position;
    if (model)                                                // lift it so its lowest point sits at floorY
        obj.position.y = floorY - model->boxMin.y * scale;    // (boxMin.y is how far the model goes below its origin)
    obj.startPosition = obj.position;                         // remember the start values
    obj.startRotation = obj.rotation;
    obj.startScale = obj.scale;
    return obj;
}

glm::mat4 objectMatrix(const SceneObject& obj) {
    glm::vec3 rot = obj.rotation + obj.extraRotation;         // normal rotation + animation rotation
    glm::mat4 model = glm::mat4(1.0f);                        // start with "no change"
    // read right to left: scale first, then rotate, then move (Lab 2 shows what goes wrong in another order)
    model = glm::translate(model, obj.position + obj.offset);                              // 3. move into place
    model = glm::rotate(model, glm::radians(rot.y), glm::vec3(0.0f, 1.0f, 0.0f));          // 2. turn around Y
    model = glm::rotate(model, glm::radians(rot.x), glm::vec3(1.0f, 0.0f, 0.0f));          //    then X
    model = glm::rotate(model, glm::radians(rot.z), glm::vec3(0.0f, 0.0f, 1.0f));          //    then Z
    model = glm::scale(model, obj.scale * obj.extraScale);                                 // 1. resize
    return model;
}

void drawObject(const SceneObject& obj, Shader& shader) {
    if (!obj.model) return;                                   // no model loaded: nothing to draw
    shader.setMat4("model", objectMatrix(obj));               // this object's own model matrix
    shader.setVec3("tint", obj.tint);                         // its colour multiplier
    shader.setVec3("screenTint", obj.screenTint);             // NEW: its screen-only colour multiplier
    bindNoShine(shader);                                      // default "not shiny"; models with a specular map override it
    obj.model->Draw(shader);                                  // draw all its meshes
}

void resetObject(SceneObject& obj) {
    obj.position = obj.startPosition;                         // back to where it started
    obj.rotation = obj.startRotation;
    obj.scale = obj.startScale;
    obj.offset = glm::vec3(0.0f);                             // clear all animation extras
    obj.extraRotation = glm::vec3(0.0f);
    obj.extraScale = 1.0f;
    obj.tint = glm::vec3(1.0f);
    obj.screenTint = glm::vec3(1.0f);
}

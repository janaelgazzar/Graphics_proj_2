
#include <glm/gtc/matrix_transform.hpp>
#include "SceneObject.h"
#include "Texture.h"

SceneObject makeObject(Model* model, glm::vec3 position, float rotationY, float scale, float floorY) {
    SceneObject obj;                     // new object with data type sceneObject
    //setting the variables
    obj.model = model; 
    obj.rotation = glm::vec3(0.0f, rotationY, 0.0f);          
    obj.scale = glm::vec3(scale);                             // same size on all axes
    obj.position = position;
    if (model)                                                // lift it so its lowest point sits at floorY
        obj.position.y = floorY - model->boxMin.y * scale;    
    obj.startPosition = obj.position;                         // remember the start values
    obj.startRotation = obj.rotation;
    obj.startScale = obj.scale;
    return obj;
}

glm::mat4 objectMatrix(const SceneObject& obj) {
    glm::vec3 rot = obj.rotation + obj.extraRotation;         // normal rotation + animation rotation
    glm::mat4 model = glm::mat4(1.0f);                        // start with "no change"
    // read right to left: scale first, then rotate, then move (Lab 2 shows what goes wrong in another order)
    model = glm::translate(model, obj.position + obj.offset);                              // m1 
    model = glm::rotate(model, glm::radians(rot.y), glm::vec3(0.0f, 1.0f, 0.0f));          // m2 * m1 (rotate abouyt Y first, then X, then Z)
    model = glm::rotate(model, glm::radians(rot.x), glm::vec3(1.0f, 0.0f, 0.0f));          
    model = glm::rotate(model, glm::radians(rot.z), glm::vec3(0.0f, 0.0f, 1.0f));          
    model = glm::scale(model, obj.scale * obj.extraScale);                                 // m3 * m2 * m1

    // same as tutorial m= m3 *  m2 * m1
    return model;
}

void drawObject(const SceneObject& obj, Shader& shader) {
    if (!obj.model) return;                                   // no model loaded
    shader.setMat4("model", objectMatrix(obj));               // returns the model matrix from function above
    shader.setVec3("tint", obj.tint);                         // its colour multiplier
    shader.setVec3("screenTint", obj.screenTint);             // its screen-only colour multiplier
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

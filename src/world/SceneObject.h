#pragma once
// SceneObject.h: one placed model with its OWN model matrix (translate, rotate, scale) + its start values for reset
#include <glm/glm.hpp>
#include "Model.h"
#include "Shader.h"

struct SceneObject {
    Model* model = nullptr;                  // which model to draw
    glm::vec3 position = glm::vec3(0.0f);    // where it stands
    glm::vec3 rotation = glm::vec3(0.0f);    // degrees around x, y, z
    glm::vec3 scale    = glm::vec3(1.0f);    // size

    // start values, copied back on reset ("the object must return to its initial state")
    glm::vec3 startPosition, startRotation, startScale;

    // animation extras: interactions/horror change these, reset puts them back to "nothing"
    glm::vec3 offset        = glm::vec3(0.0f);   // extra movement added to position
    glm::vec3 extraRotation = glm::vec3(0.0f);   // extra degrees added to rotation
    float     extraScale    = 1.0f;              // extra size multiplier
    glm::vec3 tint          = glm::vec3(1.0f);   // colour multiplier (1,1,1 = normal colours)
    glm::vec3 screenTint    = glm::vec3(1.0f);   // NEW: colour multiplier for the screens only (models with a glow map)
    bool      fixedInPlace  = false;             // NEW: true = horror mode doesn't sway it (the room shell, objects made of 2 parts)
};

// Makes an object. floorY = where its BOTTOM should be (0 = standing on the ground); uses the model's bounding box.
SceneObject makeObject(Model* model, glm::vec3 position, float rotationY, float scale, float floorY = 0.0f);
glm::mat4 objectMatrix(const SceneObject& obj);          // translate * rotate * scale
void drawObject(const SceneObject& obj, Shader& shader);
void resetObject(SceneObject& obj);                      // back to start values, extras cleared

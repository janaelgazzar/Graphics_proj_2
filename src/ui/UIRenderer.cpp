// UIRenderer.cpp
// FROM: Project 1 Draw.cpp (drawRect with x, y = centre, ortho screen projection, GL_BLEND for see-through colours)
// FROM: Lab 3 main.cpp (VAO/VBO for a shape, u_Transform + u_Highlight uniforms)
// NEW: glDisable(GL_DEPTH_TEST) while drawing UI, so the 3D world can't hide the buttons
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include "UIRenderer.h"
#include "Shader.h"
#include "Config.h"

static Shader* uiShader = nullptr;
static unsigned int squareVAO = 0;          // a 1x1 square centred on (0,0)

void initUI() {
    uiShader = new Shader(SHADER_DIR "ui.vert", SHADER_DIR "ui.frag");
    float vertices[] = {                    // 2 triangles, corners at -0.5 .. 0.5
        -0.5f, -0.5f,
         0.5f, -0.5f,
         0.5f,  0.5f,
         0.5f,  0.5f,
        -0.5f,  0.5f,
        -0.5f, -0.5f,
    };
    unsigned int VBO;
    glGenVertexArrays(1, &squareVAO);       // Lab 3: VAO + VBO
    glGenBuffers(1, &VBO);
    glBindVertexArray(squareVAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);   // 2 floats per corner
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
}

void beginUI() {
    glDisable(GL_DEPTH_TEST);                            // 2D goes on top of everything
    glEnable(GL_BLEND);                                  // let alpha make things see-through (Project 1 main.cpp)
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);   // new colour * alpha + old colour * (1 - alpha)
}

void endUI() {
    glDisable(GL_BLEND);                                 // 3D models are solid
    glEnable(GL_DEPTH_TEST);                             // 3D needs depth again
}

void drawRect(float x, float y, float w, float h, glm::vec4 color, float highlight) {
    if (!uiShader) return;
    glm::mat4 projection = glm::ortho(0.0f, (float)SCREEN_W, 0.0f, (float)SCREEN_H);   // pixels -> OpenGL
    glm::mat4 transform = glm::mat4(1.0f);
    transform = glm::translate(transform, glm::vec3(x, y, 0.0f));   // move the square's centre to (x, y)
    transform = glm::scale(transform, glm::vec3(w, h, 1.0f));       // make it w by h pixels
    uiShader->use();
    uiShader->setMat4("u_Transform", projection * transform);       // Lab 3 name
    uiShader->setVec4("u_Color", color);
    uiShader->setFloat("u_Highlight", highlight);                   // Lab 3 name
    glBindVertexArray(squareVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

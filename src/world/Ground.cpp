// Ground.cpp: a quad with 8 floats per vertex (position, normal, uv)
// FROM: Lab 5 6_multiple_lights.cpp (8 floats per vertex + the 3 glVertexAttribPointer lines with 8 * sizeof(float))
// FROM: Lab 3 main.cpp (indices + EBO + glDrawElements)
// NEW: texture coordinates bigger than 1 so the floor image repeats (GL_REPEAT), the backup checker colour
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Ground.h"
#include "Texture.h"

void initGround(Ground& g, float halfSize, float tiles, const char* texturePath, glm::vec3 backupColour) {
    float s = halfSize;                   // short name
    float vertices[] = {
        // position          // normal (up)     // uv (0..tiles so the image repeats)
        -s, 0.0f, -s,        0.0f, 1.0f, 0.0f,   0.0f,  tiles,    // back-left
         s, 0.0f, -s,        0.0f, 1.0f, 0.0f,   tiles, tiles,    // back-right
         s, 0.0f,  s,        0.0f, 1.0f, 0.0f,   tiles, 0.0f,     // front-right
        -s, 0.0f,  s,        0.0f, 1.0f, 0.0f,   0.0f,  0.0f,     // front-left
    };
    unsigned int indices[] = {            // 2 triangles make the square
        0, 1, 2,
        2, 3, 0
    };

    unsigned int VBO, EBO;
    glGenVertexArrays(1, &g.VAO);         // Lab 3: VAO remembers the setup below
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(g.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);                                              // vertices
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);                                      // indices
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);                     // position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));   // normal
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));   // uv
    glEnableVertexAttribArray(2);
    glBindVertexArray(0);

    g.texture = loadTexture(texturePath);                 // the floor image
    if (g.texture == 0)                                   // missing file: checkerboard so we can still test
        g.texture = makeCheckerTexture(backupColour.r, backupColour.g, backupColour.b);
}

void drawGround(const Ground& g, Shader& shader) {
    if (g.VAO == 0) return;                               // NEW: room has its own floor (initGround never called)
    shader.setMat4("model", glm::mat4(1.0f));             // the floor is already in world position: identity matrix
    shader.setVec3("tint", glm::vec3(1.0f));              // no tint
    bindNoShine(shader);                                  // floor is not shiny
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g.texture);              // floor image in unit 0
    shader.setInt("material.texture_diffuse1", 0);        // diffuse sampler reads unit 0
    glBindVertexArray(g.VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);  // 6 indices = 2 triangles
    glBindVertexArray(0);
}

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Ground.h"
#include "Texture.h"

void initGround(Ground& g, float halfSize, float tiles, const char* texturePath, glm::vec3 backupColour) {//create a square floor in the xz plane, centred on (0,0,0)
    float s = halfSize;//half the width of the floor in world units
    float vertices[] = {
        // position          // normal (up)     // uv (the image repeats)
        -s, 0.0f, -s,        0.0f, 1.0f, 0.0f,   0.0f,  tiles,    // back-left
         s, 0.0f, -s,        0.0f, 1.0f, 0.0f,   tiles, tiles,    // back-right
         s, 0.0f,  s,        0.0f, 1.0f, 0.0f,   tiles, 0.0f,     // front-right
        -s, 0.0f,  s,        0.0f, 1.0f, 0.0f,   0.0f,  0.0f,     // front-left
    };
    unsigned int indices[] = {//2 triangles make the square
        0, 1, 2,
        2, 3, 0
    };

    unsigned int VBO, EBO;
    glGenVertexArrays(1, &g.VAO);//the floor's vertex array object
    glGenBuffers(1, &VBO);//the floor's vertex buffer object
    glGenBuffers(1, &EBO);//the floor's element buffer object

    glBindVertexArray(g.VAO);//bind the floor's VAO so we can set it up
    glBindBuffer(GL_ARRAY_BUFFER, VBO);//bind the floor's vertex buffer object
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);//copy the vertex data into the buffer
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);//bind the floor's element buffer object
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);//copy the index data into the buffer

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);//position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));//normal
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));//uv
    glEnableVertexAttribArray(2);
    glBindVertexArray(0);

    g.texture = loadTexture(texturePath);//the floor image
    if (g.texture == 0)//missing file                                  
        g.texture = makeCheckerTexture(backupColour.r, backupColour.g, backupColour.b);//backup texture made in code
}

void drawGround(const Ground& g, Shader& shader) {//draw the floor
    if (g.VAO == 0) return;//floor not initialised
    shader.setMat4("model", glm::mat4(1.0f));//floor is at the origin, so no model transform
    shader.setVec3("tint", glm::vec3(1.0f));//no tint, just the texture
    bindNoShine(shader);//put black texture in the specular slot so the floor is not shiny
    glActiveTexture(GL_TEXTURE0);//the diffuse texture is in unit 0
    glBindTexture(GL_TEXTURE_2D, g.texture);//bind the floor's texture to unit 0
    shader.setInt("material.texture_diffuse1", 0);//tell the shader that the diffuse texture is in unit 0
    glBindVertexArray(g.VAO);//bind the floor's VAO
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);//draw the 2 triangles that make the square
    glBindVertexArray(0);//unbind the VAO
}

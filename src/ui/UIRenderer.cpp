#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include "UIRenderer.h"
#include "Shader.h"
#include "Config.h"

static Shader* uiShader = nullptr;//the shader for drawing 2D rectangles on the screen
static unsigned int squareVAO = 0;//the vertex array object for a square that is 1x1 in size, centred on (0,0)

void initUI() {//create the shader and the square VAO for drawing rectangles
    uiShader = new Shader(SHADER_DIR "ui.vert", SHADER_DIR "ui.frag");//the shader for drawing 2D rectangles on the screen
    float vertices[] = {//the 6 corners of 2 triangles that make a square, in counter-clockwise order
        -0.5f, -0.5f,
         0.5f, -0.5f,
         0.5f,  0.5f,
         0.5f,  0.5f,
        -0.5f,  0.5f,
        -0.5f, -0.5f,
    };
    unsigned int VBO;//the vertex buffer object for the square
    glGenVertexArrays(1, &squareVAO);//the vertex array object for the square
    glGenBuffers(1, &VBO);//the vertex buffer object for the square
    glBindVertexArray(squareVAO);//bind the square's VAO so we can set it up
    glBindBuffer(GL_ARRAY_BUFFER, VBO);//bind the square's vertex buffer object
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);//copy the vertex data into the buffer
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);//tell OpenGL how to interpret the vertex data (2 floats per vertex, no stride, no offset)
    glEnableVertexAttribArray(0);//enable the vertex attribute for the square's vertices
    glBindVertexArray(0);//unbind the VAO so we don't accidentally change it later
}

void beginUI() {//switch to 2d mode
    glDisable(GL_DEPTH_TEST);//2D UI is always on top of 3D models
    glEnable(GL_BLEND);//2D UI is often transparent
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);//use alpha blending for transparency
}

void endUI() {//switch back to 3d mode
    glDisable(GL_BLEND);//3D models are opaque, so we don't need blending
    glEnable(GL_DEPTH_TEST);//3D models are in 3D space, so we need depth testing
}

void drawRect(float x, float y, float w, float h, glm::vec4 color, float highlight) {//draw a rectangle on the screen at (x, y) with width w and height h, in pixels, with the given color and highlight value
    if (!uiShader) return;//the shader hasn't been created yet
    glm::mat4 projection = glm::ortho(0.0f, (float)SCREEN_W, 0.0f, (float)SCREEN_H);//make a projection matrix that maps (0,0) to the bottom-left of the screen and (SCREEN_W, SCREEN_H) to the top-right of the screen
    glm::mat4 transform = glm::mat4(1.0f);//start with the identity matrix
    transform = glm::translate(transform, glm::vec3(x, y, 0.0f));//move the square to (x, y) in pixels
    transform = glm::scale(transform, glm::vec3(w, h, 1.0f));//scale the square to width w and height h in pixels
    uiShader->use();//activate the shader for drawing 2D rectangles on the screen
    uiShader->setMat4("u_Transform", projection * transform);//set the transform uniform in the shader to the product of the projection and transform matrices
    uiShader->setVec4("u_Color", color);//set the color uniform in the shader to the given color
    uiShader->setFloat("u_Highlight", highlight);//set the highlight uniform in the shader to the given highlight value
    glBindVertexArray(squareVAO);//bind the square's VAO so we can draw it
    glDrawArrays(GL_TRIANGLES, 0, 6);//draw the 6 vertices of the square (2 triangles)
    glBindVertexArray(0);//unbind the VAO so we don't accidentally change it later
}

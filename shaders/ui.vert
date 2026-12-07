#version 330 core
// ui.vert: flat 2D rectangles for the buttons
// FROM: Lab 3 main.cpp vertex shader (uniform mat4 u_Transform; gl_Position = u_Transform * vec4(aPos, 1.0))
layout (location = 0) in vec2 aPos;        // corner of a 1x1 square

uniform mat4 u_Transform;                  // ortho projection * move * resize, made in UIRenderer.cpp

void main()
{
    gl_Position = u_Transform * vec4(aPos, 0.0, 1.0);   // z = 0: it's flat
}

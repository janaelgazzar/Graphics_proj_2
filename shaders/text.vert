#version 330 core
// text.vert
// FROM: Project 1 Text.cpp vertexShaderSource (same code) / learnopengl.com/In-Practice/Text-Rendering
layout (location = 0) in vec4 vertex;      // xy = position on screen, zw = texture coordinate (both in one vec4)
out vec2 TexCoords;                        // sent to the fragment shader

uniform mat4 projection;                   // ortho(0, 1280, 0, 720): screen pixels -> OpenGL

void main()
{
    gl_Position = projection * vec4(vertex.xy, 0.0, 1.0);   // place the letter's corner on screen
    TexCoords = vertex.zw;                                  // which part of the letter picture
}

#version 330 core
// lighting.vert
// FROM: Lab 5 6_multiple_lights.cpp lightingVS (this whole shader is the same code)
// FROM: Model Loading lab model.vert (same 3 inputs at locations 0, 1, 2)
// (labs use 430; 330 is enough for the "OpenGL 3.3" rule and also works on Mac)

layout (location = 0) in vec3 aPos;        // vertex position   (Mesh.h attribute 0)
layout (location = 1) in vec3 aNormal;     // vertex normal     (Mesh.h attribute 1)
layout (location = 2) in vec2 aTexCoords;  // texture coordinate (Mesh.h attribute 2)

out vec3 FragPos;                          // position in the WORLD, sent to the fragment shader
out vec3 Normal;                           // normal in the world
out vec2 TexCoords;                        // uv, passed through

uniform mat4 model;                        // object -> world (each object's own translate/rotate/scale)
uniform mat4 view;                         // world -> camera (lookAt)
uniform mat4 projection;                   // camera -> screen (perspective or ortho)

void main()
{
    FragPos = vec3(model * vec4(aPos, 1.0));                 // where this vertex is in the world
    Normal = mat3(transpose(inverse(model))) * aNormal;      // normal matrix: keeps normals correct after scaling
    TexCoords = aTexCoords;                                  // uv unchanged
    gl_Position = projection * view * vec4(FragPos, 1.0);    // final screen position
}

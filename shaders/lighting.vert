#version 330 core
//from lab 5 exact. runs once le kol corner of every model
//calc where vertex appears on screen glpos. pass data to fragment dhader like uv nrormal and world pos
//input set per vertex
layout (location = 0) in vec3 aPos;        // vertex position xyz  (Mesh.h attribute 0)
layout (location = 1) in vec3 aNormal;     // vertex normal     (Mesh.h attribute 1)
layout (location = 2) in vec2 aTexCoords;  // texture coordinate u wel v (amhy point in this texture belongs to this vertex)(Mesh.h attribute 2)

//output snet lel frag 3ando matching in 
out vec3 FragPos;    // position in the world
out vec3 Normal;    // normal in the world
out vec2 TexCoords;   // uv

//set same for kol vertex ian a draw call
uniform mat4 model; // object to world .each objects own translate rotate scale
uniform mat4 view;  // move world world to see it from camera (lookAt)
uniform mat4 projection;  // camera to screen perspective 1st 3rd person or ortho in top front side 3d to 2d

void main()
{
    FragPos = vec3(model * vec4(aPos, 1.0)); // where this vertex is in the world for distance and dir of lamps. w 1 is a point if 0 no move then drop again vec3
    Normal = mat3(transpose(inverse(model))) * aNormal;  // normal matrix to keep normals correct after scaling unevenly 3 to not translate scale and rot only
    TexCoords = aTexCoords;  // uv unchanged
    gl_Position = projection * view * vec4(FragPos, 1.0); // final screen position
}
//starts n world viewmakes it rel lel cam then proj on screen
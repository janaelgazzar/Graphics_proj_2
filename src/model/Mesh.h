#pragma once
// Mesh.h
// FROM: Model Loading lab mesh.h (whole file, same code)
// A model is made of several meshes; each mesh = its own vertices + indices + textures + VAO.
// learnopengl.com/Model-Loading/Mesh

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>
#include <vector>
#include "Shader.h"

// One vertex. The field ORDER must match the glVertexAttribPointer calls below (0 = position, 1 = normal, 2 = uv)
struct Vertex {
    glm::vec3 Position;          // where the point is
    glm::vec3 Normal;            // which way the surface faces (needed for lighting)
    glm::vec2 TexCoords;         // which pixel of the texture goes here
};

// One loaded texture. path is kept so the same file is not loaded twice
struct Texture {
    unsigned int id;             // OpenGL texture id
    std::string type;            // "texture_diffuse" (colours) or "texture_specular" (shine)
    std::string path;            // file name
};

class Mesh {
public:
    std::vector<Vertex>       vertices;
    std::vector<unsigned int> indices;    // which 3 vertices make each triangle (EBO, Lab 3)
    std::vector<Texture>      textures;
    unsigned int VAO;

    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures)
        : vertices(vertices), indices(indices), textures(textures)
    {
        setupMesh();                      // upload everything to the GPU once
    }

    // Binds the textures, then draws. Sampler names are "material.texture_diffuse1", "material.texture_specular1", ...
    // so lighting.frag must have them inside a struct called material.
    void Draw(Shader& shader)
    {
        unsigned int diffuseNr = 1;       // counts diffuse textures: texture_diffuse1, texture_diffuse2...
        unsigned int specularNr = 1;      // counts specular textures
        // NOT IN THE LABS: the lab's Draw only counts diffuse and specular textures. The glow map (emissive) is our
        // addition, see the note in lighting.frag.
        unsigned int emissiveNr = 1;      // NEW: counts glow (screen mask) textures
        bool hasEmissive = false;

        for (unsigned int i = 0; i < textures.size(); i++)
        {
            glActiveTexture(GL_TEXTURE0 + i);              // use texture unit i
            std::string number;
            std::string name = textures[i].type;
            if (name == "texture_diffuse")
                number = std::to_string(diffuseNr++);
            else if (name == "texture_specular")
                number = std::to_string(specularNr++);
            else if (name == "texture_emissive") {
                number = std::to_string(emissiveNr++);
                hasEmissive = true;
            }

            shader.setInt(("material." + name + number), i);   // tell the sampler which unit to read
            glBindTexture(GL_TEXTURE_2D, textures[i].id);       // put the texture in that unit
        }
        shader.setInt("hasEmissive", hasEmissive ? 1 : 0);  // NEW: tells lighting.frag if this mesh has a screen mask
        glActiveTexture(GL_TEXTURE0);                      // back to unit 0 for whatever draws next

        glBindVertexArray(VAO);                            // this mesh's vertex setup
        glDrawElements(GL_TRIANGLES, (unsigned int)indices.size(), GL_UNSIGNED_INT, 0);   // draw with the EBO
        glBindVertexArray(0);
    }

private:
    unsigned int VBO, EBO;

    // FROM: Lab 3 main.cpp (glGenVertexArrays / glGenBuffers / glBufferData / EBO), here filled by Assimp
    void setupMesh()
    {
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glGenBuffers(1, &EBO);

        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);                                                    // vertex data
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);                                            // index data
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

        // offsetof finds where each field starts inside Vertex, instead of counting bytes by hand
        glEnableVertexAttribArray(0);     // location 0 = position
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Position));
        glEnableVertexAttribArray(1);     // location 1 = normal
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Normal));
        glEnableVertexAttribArray(2);     // location 2 = texture coordinates
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, TexCoords));

        glBindVertexArray(0);
    }
};

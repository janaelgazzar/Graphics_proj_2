#pragma once
// Model.h: Assimp reads a .obj/.fbx file, we walk its node tree and turn every aiMesh into our Mesh.
// FROM: Model Loading lab model.h (whole class + TextureFromFile, same code)
// NEW: boxMin / boxMax (lowest and highest corner of the model), so we can put things ON the floor
// NEW: STB_IMAGE_IMPLEMENTATION moved to Texture.cpp (see the note below)
// learnopengl.com/Model-Loading/Assimp and /Model-Loading/Model

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <assimp/Importer.hpp>   // Assimp::Importer
#include <assimp/scene.h>        // aiScene, aiNode, aiMesh
#include <assimp/postprocess.h>  // aiProcess_ flags

// stb_image's code is compiled ONCE in Texture.cpp (STB_IMAGE_IMPLEMENTATION is there, not here).
// The lab defined it here, but the lab had only one .cpp; we include Model.h from many .cpp files.
#include "stb_image.h"

#include "Mesh.h"
#include "Shader.h"
#include "Texture.h"              // NEW: makeColourTexture

#include <string>
#include <vector>
#include <iostream>
#include <cstring>               // strcmp
#include <cfloat>                // FLT_MAX
#include <fstream>               // NEW: std::ifstream, to check a texture file exists

unsigned int TextureFromFile(const char* path, const std::string& directory);
std::string findTextureFile(const std::string& rawPath, const std::string& directory);

class Model {
public:
    std::vector<Texture> textures_loaded;  // cache: don't load the same image twice
    std::vector<Mesh>    meshes;           // all the pieces of the model
    std::string directory;                 // folder of the model file (textures are next to it)
    // NEW (not in the lab): the bounding box
    // NOT IN THE LABS OR LEARNOPENGL (Model Loading has no bounding box). It is only glm::min / glm::max over the
    // vertices Assimp gives us. Lab way instead: type a Y offset by hand for every model in the scene files.
    glm::vec3 boxMin = glm::vec3(FLT_MAX);   // NEW: smallest x,y,z of all vertices
    glm::vec3 boxMax = glm::vec3(-FLT_MAX);  // NEW: biggest x,y,z of all vertices

    Model() {}                             // NEW: empty model, filled in code (the test cubes in ModelLibrary.cpp)

    Model(const std::string& path)
    {
        loadModel(path);
        if (meshes.empty()) {              // file not found / empty: avoid a crazy box
            boxMin = glm::vec3(0.0f);
            boxMax = glm::vec3(0.0f);
        }
    }

    void Draw(Shader& shader)
    {
        for (unsigned int i = 0; i < meshes.size(); i++)   // draw every piece
            meshes[i].Draw(shader);
    }

private:
    void loadModel(const std::string& path)
    {
        Assimp::Importer importer;
        // Triangulate: everything becomes triangles. FlipUVs: images have (0,0) top-left, OpenGL bottom-left.
        // GenNormals: invent normals for models that have none (lighting needs them).
        const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenNormals);

        if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)   // failed to load
        {
            std::cout << "ERROR::ASSIMP:: " << path << " : " << importer.GetErrorString() << std::endl;
            return;
        }
        directory = path.substr(0, path.find_last_of('/'));   // "assets/models/sofa/sofa.obj" -> "assets/models/sofa"

        processNode(scene->mRootNode, scene);                 // start at the root of the tree
    }

    // Assimp keeps meshes in a tree of nodes. We just collect every mesh from every node into one list.
    void processNode(aiNode* node, const aiScene* scene)
    {
        for (unsigned int i = 0; i < node->mNumMeshes; i++)           // this node's meshes
        {
            aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
            meshes.push_back(processMesh(mesh, scene));
        }
        for (unsigned int i = 0; i < node->mNumChildren; i++)         // then its children (recursion)
            processNode(node->mChildren[i], scene);
    }

    // Converts one aiMesh (Assimp's format) into our Vertex / index / Texture lists
    Mesh processMesh(aiMesh* mesh, const aiScene* scene)
    {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        std::vector<Texture> textures;

        for (unsigned int i = 0; i < mesh->mNumVertices; i++)        // every vertex
        {
            Vertex vertex;
            vertex.Position = glm::vec3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);
            boxMin = glm::min(boxMin, vertex.Position);               // NEW: grow the bounding box
            boxMax = glm::max(boxMax, vertex.Position);

            if (mesh->HasNormals())
                vertex.Normal = glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
            else
                vertex.Normal = glm::vec3(0.0f, 1.0f, 0.0f);

            if (mesh->mTextureCoords[0])                              // only the first set of uvs
                vertex.TexCoords = glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
            else
                vertex.TexCoords = glm::vec2(0.0f, 0.0f);

            vertices.push_back(vertex);
        }

        for (unsigned int i = 0; i < mesh->mNumFaces; i++)           // every triangle -> 3 indices
        {
            aiFace face = mesh->mFaces[i];
            for (unsigned int j = 0; j < face.mNumIndices; j++)
                indices.push_back(face.mIndices[j]);
        }

        aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];   // the mesh's material (its textures)
        std::vector<Texture> diffuseMaps = loadMaterialTextures(material, aiTextureType_DIFFUSE, "texture_diffuse");
        textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());
        std::vector<Texture> specularMaps = loadMaterialTextures(material, aiTextureType_SPECULAR, "texture_specular");
        textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());
        // NEW: glow map (map_Ke in the .mtl). Only used as a mask: it marks screens, so an interaction can colour just them
        std::vector<Texture> emissiveMaps = loadMaterialTextures(material, aiTextureType_EMISSIVE, "texture_emissive");
        textures.insert(textures.end(), emissiveMaps.begin(), emissiveMaps.end());

        // NOT IN THE LABS: the lab just prints "Texture failed to load" and leaves the mesh without a texture.
        // We keep this fallback because one .mtl (Hospital+waiting+room_main) points at a file that is not on this
        // computer, and without it that mesh would show a neighbouring mesh's picture.
        // NEW: no diffuse image (material has none, or the file is missing) -> use the material's colour (Kd in the .mtl)
        // as a 1x1 texture. Without this the mesh would sample whatever texture the previous mesh left bound.
        if (diffuseMaps.empty()) {
            aiColor3D kd(0.8f, 0.8f, 0.8f);
            material->Get(AI_MATKEY_COLOR_DIFFUSE, kd);
            Texture colour;
            colour.id = makeColourTexture(kd.r, kd.g, kd.b);
            colour.type = "texture_diffuse";
            colour.path = "colour";
            textures.insert(textures.begin(), colour);
        }

        return Mesh(vertices, indices, textures);
    }

    // Loads all textures of one type from a material, reusing any we already loaded
    std::vector<Texture> loadMaterialTextures(aiMaterial* mat, aiTextureType type, const std::string& typeName)
    {
        std::vector<Texture> textures;
        for (unsigned int i = 0; i < mat->GetTextureCount(type); i++)
        {
            aiString str;
            mat->GetTexture(type, i, &str);                          // file name of the texture

            bool alreadyLoaded = false;
            for (unsigned int j = 0; j < textures_loaded.size(); j++)   // already loaded?
            {
                if (std::strcmp(textures_loaded[j].path.c_str(), str.C_Str()) == 0)
                {
                    textures.push_back(textures_loaded[j]);          // reuse it
                    alreadyLoaded = true;
                    break;
                }
            }
            if (!alreadyLoaded)                                       // new: load it from disk
            {
                // NOT IN THE LABS: LearnOpenGL's Model page only says to edit the .mtl by hand when a path is wrong.
                // The lab way = open the .mtl, change the path to the file name and keep the image next to the model.
                // We do it in code so nobody has to edit the models.
                // NEW: models exported on someone else's PC point at their own folders (e.g. "D:\Blender\...\wood.png").
                // We look for the file NAME next to the model instead, and skip the texture if it isn't there.
                std::string file = findTextureFile(str.C_Str(), directory);
                if (file.empty()) {
                    std::cout << "Texture not found (using material colour): " << str.C_Str() << std::endl;
                    continue;
                }
                Texture texture;
                texture.id = TextureFromFile(file.c_str(), directory);
                texture.type = typeName;
                texture.path = str.C_Str();
                textures.push_back(texture);
                textures_loaded.push_back(texture);                  // remember it
            }
        }
        return textures;
    }
};

// NEW: some .mtl files point at folders on the PC they were made on (e.g. "C:/Users/someone/.../wood.png").
// If the path as written isn't next to the model, try just the file name. Returns "" if neither exists.
inline std::string findTextureFile(const std::string& path, const std::string& directory)
{
    if (std::ifstream(directory + '/' + path).good()) return path;              // the path as written
    std::string name = path.substr(path.find_last_of("/\\") + 1);              // "C:/x/y/wood.png" -> "wood.png"
    if (std::ifstream(directory + '/' + name).good()) return name;              // just the name, next to the model
    return "";
}

// Loads an image next to the model into an OpenGL texture (same as the lab)
inline unsigned int TextureFromFile(const char* path, const std::string& directory)
{
    std::string filename = directory + '/' + std::string(path);

    unsigned int textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;
    // BACK TO THE LAB: the last number is 0 = keep the file's own number of channels (Model Loading lab model.h).
    unsigned char* data = stbi_load(filename.c_str(), &width, &height, &nrComponents, 0);   // read the image
    if (data)
    {
        // FROM: Model Loading lab model.h (the format follows the channel count: 1 = GL_RED, 3 = GL_RGB, 4 = GL_RGBA)
        GLenum format = GL_RGB;
        if (nrComponents == 1)      format = GL_RED;
        else if (nrComponents == 3) format = GL_RGB;
        else if (nrComponents == 4) format = GL_RGBA;
        else if (nrComponents == 2) format = GL_RG;                          // NEW (not in the lab): grey + alpha images

        // NOT IN THE LABS (needs OpenGL knowledge from LearnOpenGL's Text Rendering chapter, which uses the same call):
        // OpenGL reads each row of pixels starting at a multiple of 4 bytes by default. A 3-channel image whose width
        // is not a multiple of 4 then comes out skewed, so we tell it to read the rows tightly packed.
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);   // upload (lab line)

        // NOT IN THE LABS: with GL_RED only the red channel exists, so a grey image would show up red in our shader
        // (vec3(texture(...)) = (r, 0, 0)). The swizzle says "green and blue read the red channel too" = grey again.
        if (nrComponents == 1) {
            GLint swizzle[4] = { GL_RED, GL_RED, GL_RED, GL_ONE };
            glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, swizzle);
        } else if (nrComponents == 2) {                                      // grey + alpha: red = grey, green = alpha
            GLint swizzle[4] = { GL_RED, GL_RED, GL_RED, GL_GREEN };
            glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, swizzle);
        }
        glGenerateMipmap(GL_TEXTURE_2D);                                                            // smaller copies for far away

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);                // repeat outside 0..1
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);   // smooth when far
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);                 // smooth when close

        stbi_image_free(data);                        // GPU has a copy now
    }
    else
    {
        std::cout << "Texture failed to load at path: " << filename << std::endl;
        stbi_image_free(data);
    }
    return textureID;
}

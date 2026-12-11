#pragma once


#include <glad/glad.h>
#include <glm/glm.hpp>

#include <assimp/Importer.hpp>   // to get Assimp::Importer 3ashan ye2ra el file
#include <assimp/scene.h>        // this gives el data types that the importer returns
#include <assimp/postprocess.h>  // aiProcess_ flags


#include "stb_image.h" // to read images into memory the lab uses it in Texture.h, we use it here too

#include "Mesh.h"                       
#include "Shader.h"
#include "Texture.h"              

#include <string>
#include <vector>
#include <iostream>
#include <cstring>               
#include <cfloat>                
#include <fstream>               

unsigned int TextureFromFile(const char* path, const std::string& directory);
std::string findTextureFile(const std::string& rawPath, const std::string& directory);     // functions that will be implemented like any .h file

class Model {
public:
    std::vector<Texture> textures_loaded;  // to see what i already loaded to avoid loading the same texture twice 
    std::vector<Mesh>    meshes;           // all the pieces of the model
    std::string directory;                 // file path of the model
    
    //find the boundaries of the whole model to be able to allign it when placing it in the scene
    glm::vec3 boxMin = glm::vec3(FLT_MAX);     //ben start b a very big number so for sure el minimum smaller than that 
    glm::vec3 boxMax = glm::vec3(-FLT_MAX);    // the opposite we start witha ver small number to be able to get the maximum

    Model() {}                             // empty constructor

    Model(const std::string& path)         //model constructor that takes a file path and loads the model from it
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
        
        //when assimp reads a file it returns a pointer to a scene that contains all the data of the model 
        const aiScene* scene = importer.ReadFile(path, 
                                                aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenNormals);  //tell the importer to triangulate the faces, flip the UVs and generate normals if they are missing

        //no scene || it loaded but no all of it || there's no root to start with 
        if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)   // failed to load
        {
            std::cout << "ERROR::ASSIMP:: " << path << " : " << importer.GetErrorString() << std::endl;
            return;
        }
        directory = path.substr(0, path.find_last_of('/'));   // "assets/models/sofa/sofa.obj" -> "assets/models/sofa" to just get the folder path not the file itsdelf

        processNode(scene->mRootNode, scene);                 // start at the root of the tree
    }

    // Assimp keeps meshes in a tree of nodes. We just collect every mesh from every node into one list.
    void processNode(aiNode* node, const aiScene* scene)
    {                                //total number of meshes for this node
        for (unsigned int i = 0; i < node->mNumMeshes; i++)           // this node's meshes
        {
            aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
            meshes.push_back(processMesh(mesh, scene));
        }
        for (unsigned int i = 0; i < node->mNumChildren; i++)         // then its children (recursion)
            processNode(node->mChildren[i], scene);
    }

    // Converts one aiMesh (Assimp's format) into our Vertex,  index , Texture lists
    Mesh processMesh(aiMesh* mesh, const aiScene* scene)
    {
        std::vector<Vertex> vertices;              // 1 per corner
        std::vector<unsigned int> indices;         // 3 per triangle
        std::vector<Texture> textures;             // pictures used for this mesh 

        for (unsigned int i = 0; i < mesh->mNumVertices; i++)        // every vertex
        {
            Vertex vertex;
            vertex.Position = glm::vec3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);  //copy the x,yz of every corner into a normal vector
            //for every vertex check if it is the smallest/biggest values yet ti update bounding box
            boxMin = glm::min(boxMin, vertex.Position);               
            boxMax = glm::max(boxMax, vertex.Position);

            if (mesh->HasNormals())
                vertex.Normal = glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);    //get the normal vector of every corner if it exists
            else
                vertex.Normal = glm::vec3(0.0f, 1.0f, 0.0f);

            if (mesh->mTextureCoords[0])                              // only the first set of uvs
                vertex.TexCoords = glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);  //sets the uv for every corner 
            else
                vertex.TexCoords = glm::vec2(0.0f, 0.0f);

            vertices.push_back(vertex);   //as the lab says we have to push the vertex into the list of vertices for this mesh
        }

        for (unsigned int i = 0; i < mesh->mNumFaces; i++)           // every triangle -> 3 indices
        {
            aiFace face = mesh->mFaces[i];
            for (unsigned int j = 0; j < face.mNumIndices; j++)
                indices.push_back(face.mIndices[j]);                 //to have 1 list of indices for the whole mesh instead of 1 list per triangle
        }
                                    //all materials are stored in the scene, each mesh has an index to its material
        aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];   // the mesh's material (its textures)
        // loadMaterialTextures takes (material, texture type, sampler name) .
        std::vector<Texture> diffuseMaps = loadMaterialTextures(material, aiTextureType_DIFFUSE, "texture_diffuse"); 
        //insert these textres after the last one in the list of textures
        textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());
        std::vector<Texture> specularMaps = loadMaterialTextures(material, aiTextureType_SPECULAR, "texture_specular");
        textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());
        //glows picture like the heartbeat interaction 
        std::vector<Texture> emissiveMaps = loadMaterialTextures(material, aiTextureType_EMISSIVE, "texture_emissive");
        textures.insert(textures.end(), emissiveMaps.begin(), emissiveMaps.end());

        // just in case the model has no diffuse texture, we make a 1x1 texture of the material's diffuse colour (or grey if it doesn't have one)
        if (diffuseMaps.empty()) {                              // no color picture came back?
            aiColor3D kd(0.8f, 0.8f, 0.8f);                    // start with light grey, just in case
            material->Get(AI_MATKEY_COLOR_DIFFUSE, kd);        // read the label's plain color (Kd) into kd
            Texture colour;                                    // make a new picture entry
            colour.id = makeColourTexture(kd.r, kd.g, kd.b);   // a 1×1 picture of that color, on the GPU
            colour.type = "texture_diffuse";                   // tag it as THE color picture
            colour.path = "colour";                            // a placeholder name
            textures.insert(textures.begin(), colour);         // put it FIRST in the bag
        }

        return Mesh(vertices, indices, textures);
    }

    // reads the picture names from the material, avoids loading the same one twice
    std::vector<Texture> loadMaterialTextures(aiMaterial* mat, aiTextureType type, const std::string& typeName)
    {
        std::vector<Texture> textures;
                                        //for this type of texture check how many pictures are there in the material
        for (unsigned int i = 0; i < mat->GetTextureCount(type); i++)
        {
            aiString str;
            mat->GetTexture(type, i, &str);                          // file name of the texture

            bool alreadyLoaded = false;
            for (unsigned int j = 0; j < textures_loaded.size(); j++)   // check what i already have
            {
                if (std::strcmp(textures_loaded[j].path.c_str(), str.C_Str()) == 0) //compares the file name and everything i already have 
                {
                    textures.push_back(textures_loaded[j]);          // reuse it
                    alreadyLoaded = true;
                    break;
                }
            }
            if (!alreadyLoaded)  // new
            {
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

                                    //which picture , the folder of ethe model
inline std::string findTextureFile(const std::string& path, const std::string& directory)
{
    if (std::ifstream(directory + '/' + path).good()) 
        return path;              // the path as written
    std::string name = path.substr(path.find_last_of("/\\") + 1);              //if the full file path was given just gibe the file name 
    if (std::ifstream(directory + '/' + name).good())   //if i can find the file in the model's folder
        return name;              // just the name, next to the model
    return "";
}

// takes an image and tuens it inro a texture on the gpu, returns the texture id. 
inline unsigned int TextureFromFile(const char* path, const std::string& directory)
{
    std::string filename = directory + '/' + std::string(path); // makes full location

    unsigned int textureID;   //have a texture id 
    glGenTextures(1, &textureID);    //emptyy texture on the gpu and links it to the id

    int width, height, nrComponents;
    //long list of numbers 
    unsigned char* data = stbi_load(filename.c_str(), &width, &height, &nrComponents, 0);   // read the image
    if (data)
    {
        // From lab depending on number of chaneels what is my format
        GLenum format = GL_RGB;
        if (nrComponents == 1)      format = GL_RED;    //grey scale
        else if (nrComponents == 3) format = GL_RGB;    //normal rgb
        else if (nrComponents == 4) format = GL_RGBA;   //rgb + alpha
        else if (nrComponents == 2) format = GL_RG;     // grey + alpha images

        // from LearnOpenGL's Text Rendering chapter
  
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);   //failsafe if it is not a multiple of 4 bytes per row (like 1,2,3) it will still work

        glBindTexture(GL_TEXTURE_2D, textureID);  //say which texture i want to work with
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);   // upload (lab line)
                     //picture,0=full size , format (how to store), wisth,height, format how data is arranged, each number is 1 byte, pixels
        
        //failsafe to fix greys cale             
        if (nrComponents == 1) {
            GLint swizzle[4] = { GL_RED, GL_RED, GL_RED, GL_ONE };
            glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, swizzle);
        } else if (nrComponents == 2) {                                      // grey + alpha: red = grey, green = alpha
            GLint swizzle[4] = { GL_RED, GL_RED, GL_RED, GL_GREEN };
            glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, swizzle);
        }
        //when decreasing ythe size use less pixels 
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

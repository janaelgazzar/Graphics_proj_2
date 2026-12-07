// ModelLibrary.cpp: one line per model file. Loading is slow, so we do it once at start-up.
// FROM: Model Loading lab main.cpp (Model ourModel("...obj") is made once BEFORE the render loop)
// NEW: keeping all models in a map by name, the "name used twice" warning, and test cubes made in code
#include "ModelLibrary.h"
#include "Texture.h"
#include <map>
#include <iostream>

static std::map<std::string, Model*> models;    // name -> loaded model

static void addModel(const std::string& name, Model* model) {
    if (models.count(name)) {                                    // rule: no repeated models
        std::cout << "WARNING: model name used twice: " << name << std::endl;
        return;
    }
    models[name] = model;                                        // remember it under its name
}

static void loadModel(const std::string& name, const std::string& path) {
    addModel(name, new Model(path));                             // load it (lab: Model ourModel("...obj"))
}

// FROM: Lab 5 6_multiple_lights.cpp (the 36-vertex cube: 3 position, 3 normal, 2 uv per vertex)
static const float CUBE_VERTICES[] = {
    // positions            // normals            // uv
    -0.5f, -0.5f, -0.5f,    0.0f,  0.0f, -1.0f,   0.0f, 0.0f,    // back face
     0.5f, -0.5f, -0.5f,    0.0f,  0.0f, -1.0f,   1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,    0.0f,  0.0f, -1.0f,   1.0f, 1.0f,
     0.5f,  0.5f, -0.5f,    0.0f,  0.0f, -1.0f,   1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,    0.0f,  0.0f, -1.0f,   0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,    0.0f,  0.0f, -1.0f,   0.0f, 0.0f,

    -0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f,   0.0f, 0.0f,    // front face
     0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f,   1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    0.0f,  0.0f,  1.0f,   1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,    0.0f,  0.0f,  1.0f,   1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,    0.0f,  0.0f,  1.0f,   0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f,   0.0f, 0.0f,

    -0.5f,  0.5f,  0.5f,   -1.0f,  0.0f,  0.0f,   1.0f, 0.0f,    // left face
    -0.5f,  0.5f, -0.5f,   -1.0f,  0.0f,  0.0f,   1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,   -1.0f,  0.0f,  0.0f,   0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,   -1.0f,  0.0f,  0.0f,   0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,   -1.0f,  0.0f,  0.0f,   0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,   -1.0f,  0.0f,  0.0f,   1.0f, 0.0f,

     0.5f,  0.5f,  0.5f,    1.0f,  0.0f,  0.0f,   1.0f, 0.0f,    // right face
     0.5f,  0.5f, -0.5f,    1.0f,  0.0f,  0.0f,   1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,    1.0f,  0.0f,  0.0f,   0.0f, 1.0f,
     0.5f, -0.5f, -0.5f,    1.0f,  0.0f,  0.0f,   0.0f, 1.0f,
     0.5f, -0.5f,  0.5f,    1.0f,  0.0f,  0.0f,   0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    1.0f,  0.0f,  0.0f,   1.0f, 0.0f,

    -0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f,   0.0f, 1.0f,    // bottom face
     0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f,   1.0f, 1.0f,
     0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f,   1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f,   1.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f,   0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f,   0.0f, 1.0f,

    -0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f,   0.0f, 1.0f,    // top face
     0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f,   1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f,   1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f,   1.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f,   0.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f,   0.0f, 1.0f,
};

// NEW: turns the cube numbers above into a Model (one Mesh with a checkerboard texture), so a test cube
// works everywhere a loaded model does
static Model* makeCubeModel(glm::vec3 colour) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    for (int i = 0; i < 36; i++) {                                     // 36 vertices = 12 triangles
        Vertex v;
        v.Position  = glm::vec3(CUBE_VERTICES[i * 8 + 0], CUBE_VERTICES[i * 8 + 1], CUBE_VERTICES[i * 8 + 2]);
        v.Normal    = glm::vec3(CUBE_VERTICES[i * 8 + 3], CUBE_VERTICES[i * 8 + 4], CUBE_VERTICES[i * 8 + 5]);
        v.TexCoords = glm::vec2(CUBE_VERTICES[i * 8 + 6], CUBE_VERTICES[i * 8 + 7]);
        vertices.push_back(v);
        indices.push_back(i);                                          // every vertex used once, in order
    }
    Texture tex;
    tex.id = makeCheckerTexture(colour.r, colour.g, colour.b);         // textured, not a flat colour
    tex.type = "texture_diffuse";                                      // Mesh::Draw binds it as material.texture_diffuse1
    tex.path = "checker";

    Model* model = new Model();                                        // empty model ...
    model->meshes.push_back(Mesh(vertices, indices, { tex }));         // ... with our one mesh
    model->boxMin = glm::vec3(-0.5f);                                  // the cube goes from -0.5 to 0.5
    model->boxMax = glm::vec3(0.5f);
    return model;
}

void loadAllModels() {
    // TEST models only, to check everything works before the real models arrive. Remove them later.
    loadModel("test_backpack", ASSET_DIR "models/_test/backpack/backpack.obj");
    addModel("test_cube_red",    makeCubeModel(glm::vec3(0.8f, 0.2f, 0.2f)));
    addModel("test_cube_blue",   makeCubeModel(glm::vec3(0.2f, 0.3f, 0.8f)));
    addModel("test_cube_yellow", makeCubeModel(glm::vec3(0.9f, 0.8f, 0.2f)));
    addModel("test_cube_green",  makeCubeModel(glm::vec3(0.2f, 0.7f, 0.3f)));
    addModel("test_cube_purple", makeCubeModel(glm::vec3(0.5f, 0.2f, 0.7f)));
    addModel("test_cube_orange", makeCubeModel(glm::vec3(0.9f, 0.5f, 0.1f)));

    // player
    // loadModel("player", ASSET_DIR "models/player/player.obj");

    // scene A (8 different models)
    // loadModel("sofa", ASSET_DIR "models/sceneA/sofa/sofa.obj");

    // scene B (8 different models, none from scene A)
    // loadModel("bed", ASSET_DIR "models/sceneB/bed/bed.obj");
}

Model* getModel(const std::string& name) {
    if (!models.count(name)) return nullptr;                     // not loaded
    return models[name];
}

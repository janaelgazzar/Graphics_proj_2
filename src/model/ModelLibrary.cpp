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
[[maybe_unused]] static Model* makeCubeModel(glm::vec3 colour) {   // test cube, not used now the real models are in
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
    // every model sits in its own folder with its .mtl and textures. They were prepared in metres with the
    // pivot at the bottom-centre (doors: on the hinge), so makeObject only needs a position, no scale.

    // player
    loadModel("player", ASSET_DIR "models/player/player.obj");   // the doctor in a white coat (1.75 m, faces +Z)

    // scene A: hospital corridor (corridor shell + 8 props)
    loadModel("corridor",          ASSET_DIR "models/sceneA/corridor/corridor.obj");
    loadModel("elevator",          ASSET_DIR "models/sceneA/elevator/elevator.obj");
    loadModel("hospital_door",     ASSET_DIR "models/sceneA/hospital_door/hospital_door.obj");
    loadModel("wheelchair",        ASSET_DIR "models/sceneA/wheelchair/wheelchair.obj");
    loadModel("stretcher",         ASSET_DIR "models/sceneA/stretcher/stretcher.obj");
    loadModel("benches",           ASSET_DIR "models/sceneA/benches/benches.obj");
    loadModel("trash_can",         ASSET_DIR "models/sceneA/trash_can/trash_can.obj");
    loadModel("trash_can_lid",     ASSET_DIR "models/sceneA/trash_can/trash_can_lid.obj");   // same model, lid split off so it can open
    loadModel("sanitizer_station", ASSET_DIR "models/sceneA/sanitizer_station/sanitizer_station.obj");
    loadModel("fire_extinguisher", ASSET_DIR "models/sceneA/fire_extinguisher/fire_extinguisher.obj");

    // scene B: patient room (room shell + 9 props, none from scene A)
    loadModel("patient_room",      ASSET_DIR "models/sceneB/room/room.obj");
    loadModel("bed",               ASSET_DIR "models/sceneB/bed/bed.obj");
    loadModel("room_door",         ASSET_DIR "models/sceneB/door/door.obj");
    loadModel("privacy_screen",    ASSET_DIR "models/sceneB/privacy_screen/privacy_screen.obj");
    loadModel("iv_stand",          ASSET_DIR "models/sceneB/iv_stand/iv_stand.obj");
    loadModel("heart_monitor",     ASSET_DIR "models/sceneB/heart_monitor/heart_monitor.obj");
    loadModel("food_table",        ASSET_DIR "models/sceneB/food_table/food_table.obj");
    loadModel("armchair",          ASSET_DIR "models/sceneB/armchair/armchair.obj");
    loadModel("sofa",              ASSET_DIR "models/sceneB/sofa/sofa.obj");
    loadModel("sofa_cushion",      ASSET_DIR "models/sceneB/sofa/sofa_cushion.obj");   // middle cushion, split off so it can puff up
    loadModel("pixar_lamp",        ASSET_DIR "models/sceneB/pixar_lamp/pixar_lamp.obj");   // desk lamp, stands on the bedside cabinet
    loadModel("pixar_lamp_bulb",   ASSET_DIR "models/sceneB/pixar_lamp/pixar_lamp_bulb.obj");   // its bulb, split off so only the bulb glows
}

Model* getModel(const std::string& name) {
    if (!models.count(name)) return nullptr;                     // not loaded
    return models[name];
}

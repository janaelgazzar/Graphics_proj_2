// SceneB.cpp: room 2. Same structure as SceneA, different models and colder lights.
// FROM: Lab 5 6_multiple_lights.cpp (attenuation 1 / 0.09 / 0.032); NEW: the colours and angles
#include "SceneB.h"
#include "ModelLibrary.h"

void loadSceneB(Scene& s) {
    s.name = "Room B";
    s.clearColor = glm::vec3(0.01f, 0.03f, 0.02f);                  // dark greenish

    // floor: 16 x 16 (green checkerboard until floorB.jpg exists)
    initGround(s.ground, 8.0f, 8.0f, ASSET_DIR "textures/floorB.jpg", glm::vec3(0.3f, 0.5f, 0.35f));
    s.bounds = { -7.5f, 7.5f, -7.5f, 7.5f };
    s.sceneMin = glm::vec3(-8.0f, 0.0f, -8.0f);
    s.sceneMax = glm::vec3(8.0f, 4.0f, 8.0f);
    s.spawn = glm::vec3(0.0f, 0.0f, 5.0f);
    s.spawnYaw = -90.0f;

    // TEST only (turned and bigger so you can tell the rooms apart). Replace with 8 models not used in room A.
    s.objects.push_back(makeObject(getModel("test_cube_green"),  glm::vec3(-2.0f, 0.0f, -2.0f),  0.0f, 1.0f));   // [0]
    s.objects.push_back(makeObject(getModel("test_backpack"),    glm::vec3( 3.0f, 0.0f, -3.0f), 45.0f, 0.7f));   // [1]
    s.objects.push_back(makeObject(getModel("test_cube_purple"), glm::vec3( 0.0f, 0.0f, -6.0f),  0.0f, 2.0f));   // [2]
    s.objects.push_back(makeObject(getModel("test_cube_orange"), glm::vec3(-5.0f, 0.0f,  3.0f), 30.0f, 0.7f));   // [3]

    // interactables (different animation types from room A, so all 4 types are used)
    s.interactables.push_back(makeInteractable(0, s.objects[0], 2.5f, 30.0f, glm::vec3(0.0f, 1.2f, 3.0f),
                                               moveAnim(glm::vec3(0.0f, 1.0f, 0.0f), 1.5f)));   // green cube rises
    s.interactables.push_back(makeInteractable(1, s.objects[1], 3.0f, 40.0f, glm::vec3(-1.5f, 1.0f, 2.5f),
                                               scaleAnim(0.4f)));                               // backpack pulses

    // 1. directional light: cold, dim
    s.lights.dir.direction = glm::vec3(0.3f, -1.0f, 0.2f);
    s.lights.dir.ambient   = glm::vec3(0.04f, 0.06f, 0.05f);
    s.lights.dir.diffuse   = glm::vec3(0.15f, 0.25f, 0.2f);
    s.lights.dir.specular  = glm::vec3(0.2f);

    // 2. point lights: sickly green lamps
    for (int i = 0; i < NR_POINT_LIGHTS; i++) {
        s.lights.points[i].constant  = 1.0f;
        s.lights.points[i].linear    = 0.09f;
        s.lights.points[i].quadratic = 0.032f;
        s.lights.points[i].ambient   = glm::vec3(0.02f, 0.05f, 0.03f);
        s.lights.points[i].diffuse   = glm::vec3(0.4f, 1.0f, 0.5f);
        s.lights.points[i].specular  = glm::vec3(0.6f, 1.0f, 0.7f);
    }
    s.lights.points[0].position = glm::vec3(-3.0f, 2.5f, -3.0f);
    s.lights.points[1].position = glm::vec3(4.0f, 2.5f, 2.0f);

    // 3. spot light: flashlight, a bit narrower and yellow
    s.lights.spot.cutOffDeg      = 10.0f;
    s.lights.spot.outerCutOffDeg = 15.0f;
    s.lights.spot.constant  = 1.0f;
    s.lights.spot.linear    = 0.09f;
    s.lights.spot.quadratic = 0.032f;
    s.lights.spot.ambient   = glm::vec3(0.0f);
    s.lights.spot.diffuse   = glm::vec3(1.0f, 0.95f, 0.7f);
    s.lights.spot.specular  = glm::vec3(1.0f);
}

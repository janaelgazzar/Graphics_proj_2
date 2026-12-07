// SceneA.cpp: room 1.
// FROM: Lab 5 6_multiple_lights.cpp (light values to start from: dir direction, attenuation 1 / 0.09 / 0.032, spot settings)
// NEW: the colours were changed to look like a dark room at night
#include "SceneA.h"
#include "ModelLibrary.h"

void loadSceneA(Scene& s) {
    s.name = "Room A";
    s.clearColor = glm::vec3(0.02f, 0.02f, 0.04f);                  // almost black night sky

    // floor: 20 x 20, image repeated 10 times (brown checkerboard until floorA.jpg exists)
    initGround(s.ground, 10.0f, 10.0f, ASSET_DIR "textures/floorA.jpg", glm::vec3(0.55f, 0.4f, 0.3f));
    s.bounds = { -9.5f, 9.5f, -9.5f, 9.5f };                        // walls a bit inside the floor edge
    s.sceneMin = glm::vec3(-10.0f, 0.0f, -10.0f);                   // whole room, for Top/Front/Side later
    s.sceneMax = glm::vec3(10.0f, 4.0f, 10.0f);
    s.spawn = glm::vec3(0.0f, 0.0f, 6.0f);                          // start near the front
    s.spawnYaw = -90.0f;                                            // looking into the room (-Z)

    // objects: makeObject(model, position (x, ignored, z), turn around Y in degrees, size)
    // FROM: Model Loading main.cpp (each model gets a translate + scale)
    // TEST only. Replace with your 8 different models, e.g.:
    // s.objects.push_back(makeObject(getModel("sofa"), glm::vec3(-4.0f, 0.0f, -6.0f), 0.0f, 1.0f));
    s.objects.push_back(makeObject(getModel("test_backpack"),    glm::vec3( 0.0f, 0.0f, -2.0f),  0.0f, 0.5f));   // [0]
    s.objects.push_back(makeObject(getModel("test_cube_red"),    glm::vec3( 4.0f, 0.0f, -4.0f),  0.0f, 1.0f));   // [1]
    s.objects.push_back(makeObject(getModel("test_cube_blue"),   glm::vec3(-5.0f, 0.0f, -6.0f), 20.0f, 1.5f));   // [2]
    s.objects.push_back(makeObject(getModel("test_cube_yellow"), glm::vec3( 6.0f, 0.0f,  4.0f), 45.0f, 0.8f));   // [3]

    // interactables: makeInteractable(object index, object, range, view angle, camera offset from its centre, animation)
    // NEW: each has its own range, angle and camera spot (required); tune these once the real models are in
    s.interactables.push_back(makeInteractable(0, s.objects[0], 3.0f, 30.0f, glm::vec3(0.0f, 0.8f, 2.5f),
                                               rotateAnim(120.0f)));                         // backpack spins
    s.interactables.push_back(makeInteractable(1, s.objects[1], 2.5f, 35.0f, glm::vec3(1.2f, 1.0f, 2.2f),
                                               colorAnim(glm::vec3(0.2f, 1.0f, 1.0f))));     // red cube turns cyan

    // 1. directional light: weak bluish moonlight
    s.lights.dir.direction = glm::vec3(-0.2f, -1.0f, -0.3f);
    s.lights.dir.ambient   = glm::vec3(0.06f, 0.06f, 0.08f);
    s.lights.dir.diffuse   = glm::vec3(0.25f, 0.25f, 0.35f);
    s.lights.dir.specular  = glm::vec3(0.3f);

    // 2. point lights: two warm lamps (attenuation 1 / 0.09 / 0.032 from the Lab 5 table)
    for (int i = 0; i < NR_POINT_LIGHTS; i++) {
        s.lights.points[i].constant  = 1.0f;
        s.lights.points[i].linear    = 0.09f;
        s.lights.points[i].quadratic = 0.032f;
        s.lights.points[i].ambient   = glm::vec3(0.05f, 0.04f, 0.03f);
        s.lights.points[i].diffuse   = glm::vec3(1.0f, 0.7f, 0.4f);   // orange-ish lamp colour
        s.lights.points[i].specular  = glm::vec3(1.0f, 0.8f, 0.6f);
    }
    s.lights.points[0].position = glm::vec3(3.0f, 2.5f, -3.0f);       // lamp 1
    s.lights.points[1].position = glm::vec3(-4.0f, 2.5f, 3.0f);       // lamp 2

    // 3. spot light: the player's flashlight (position/direction are set every frame in Game.cpp)
    s.lights.spot.cutOffDeg      = 12.5f;                             // Lab 5 inner angle
    s.lights.spot.outerCutOffDeg = 17.5f;                             // Lab 5 uses 15; 17.5 gives a softer edge
    s.lights.spot.constant  = 1.0f;
    s.lights.spot.linear    = 0.09f;
    s.lights.spot.quadratic = 0.032f;
    s.lights.spot.ambient   = glm::vec3(0.0f);
    s.lights.spot.diffuse   = glm::vec3(1.0f);                        // white beam
    s.lights.spot.specular  = glm::vec3(1.0f);
}

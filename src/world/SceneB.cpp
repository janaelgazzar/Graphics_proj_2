// SceneB.cpp: room 2, the patient room (6.7 x 5.1 m, 2.4 m high). Same structure as SceneA, different models, same neutral light.
// FROM: Lab 5 6_multiple_lights.cpp (attenuation 1 / 0.09 / 0.032); NEW: the colours and angles
#include "SceneB.h"
#include "ModelLibrary.h"

void loadSceneB(Scene& s) {
    s.name = "Patient Room";
    s.clearColor = glm::vec3(0.02f, 0.02f, 0.03f);                  // almost black (only seen outside the room)

    // the room model brings its own floor, walls and ceiling (and the cabinets, shelf, drawer, table,
    // oxygen tanks, sign, TV arm and lamp), so no initGround here.
    // Inside it spans x -3.2..3.2, z -2.4..2.4, ceiling at y 2.42. Floor at y = 0.
    s.objects.push_back(makeObject(getModel("patient_room"), glm::vec3(0.0f), 0.0f, 1.0f));  // [0]
    s.objects[0].fixedInPlace = true;                               // horror mode must not swing the walls
    s.bounds = { -2.9f, 2.9f, -2.1f, 2.1f };                        // a bit inside the walls
    s.sceneMin = glm::vec3(-3.36f, 0.0f, -2.56f);                   // whole room, for Top/Front/Side
    s.sceneMax = glm::vec3(3.36f, 2.45f, 2.56f);
    s.viewCutaway = glm::vec3(0.16f, 0.1f, 0.16f);                  // side: one wall, top: ceiling, front: door wall
    s.spawn = glm::vec3(0.6f, 0.0f, 1.2f);                          // just inside the door, 2.3 m from the sofa wall so the
                                                                    // third person camera (2.2 m behind) has room and follows at once
    s.spawnYaw = 180.0f;                                            // looking at the bed (-X)

    // the models are already in metres and turned the right way, so rotation 0 and size 1
    s.objects.push_back(makeObject(getModel("bed"),            glm::vec3(-2.136f, 0.0f,  0.022f), 0.0f, 1.0f));   // [1]
    s.objects.push_back(makeObject(getModel("room_door"),      glm::vec3( 0.415f, 0.0f,  2.399f), 0.0f, 1.0f));   // [2] pivot = hinge
    s.objects.push_back(makeObject(getModel("privacy_screen"), glm::vec3(-0.227f, 0.0f,  0.052f), 0.0f, 1.0f));   // [3]
    s.objects.push_back(makeObject(getModel("iv_stand"),       glm::vec3(-2.946f, 0.0f,  0.761f), 0.0f, 1.0f));   // [4]
    s.objects.push_back(makeObject(getModel("heart_monitor"),  glm::vec3(-2.800f, 0.0f,  1.466f), 0.0f, 1.0f));   // [5]
    // the food table is an overbed table: its tray sticks out from a post on one side (+X in the model).
    // Turned -90 degrees so the tray points at the bed (+Z); it waits beside the bed, level with the patient's lap.
    s.objects.push_back(makeObject(getModel("food_table"),     glm::vec3(-2.300f, 0.0f, -1.370f), -90.0f, 1.0f));  // [6]
    s.objects.push_back(makeObject(getModel("armchair"),       glm::vec3( 1.809f, 0.0f, -1.937f), 0.0f, 1.0f));   // [7]
    s.objects.push_back(makeObject(getModel("sofa"),           glm::vec3( 2.828f, 0.0f,  0.010f), 0.0f, 1.0f));   // [8]
    // the bedside cabinet is part of the room model: top at y 0.521, between x -3.16..-2.78 and z -1.01..-0.63.
    // The last argument (floorY) stands the lamp on the cabinet top instead of the floor.
    // Turned 90 degrees so its head (which faces -X in the model) points at the bed (+Z).
    s.objects.push_back(makeObject(getModel("pixar_lamp"),     glm::vec3(-2.967f, 0.0f, -0.850f), 90.0f, 1.0f, 0.521f));   // [9]

    // parts split off their models (same models, NOT extra ones) so they can be animated on their own.
    // Their origin is their bottom-centre; floorY puts that bottom back where it was.
    // Each index is saved in a variable when the object is added, so adding objects above can't shift them.
    // the lamp's bulb: in the lamp model it sits at (-0.081, 0.321, 0.046). The lamp is turned 90 degrees,
    // which turns that offset into (0.046, 0.321, 0.081), so the bulb gets the same turn and the turned offset.
    int bulb = (int)s.objects.size();
    s.objects.push_back(makeObject(getModel("pixar_lamp_bulb"), glm::vec3(-2.967f + 0.046f, 0.0f, -0.850f + 0.081f), 90.0f, 1.0f, 0.521f + 0.321f));
    int cushion = (int)s.objects.size();                            // the sofa's middle cushion
    s.objects.push_back(makeObject(getModel("sofa_cushion"),    glm::vec3(2.828f + 0.085f, 0.0f, 0.010f - 0.028f), 0.0f, 1.0f, 0.351f));
    s.objects[8].fixedInPlace = true;                               // horror mode: parts must not sway away from their model
    s.objects[cushion].fixedInPlace = true;                         //   (sofa + cushion, lamp + bulb)
    s.objects[9].fixedInPlace = true;
    s.objects[bulb].fixedInPlace = true;
    s.lampObject = bulb;                                            // when the bulb glows, point light 0 lights up too
    s.lampLight  = 0;

    // NEW: this room is small (6.7 x 5.1 m): walk slower and keep the third person camera closer than in the corridor
    s.moveSpeed      = 2.5f;
    s.cameraDistance = 2.2f;
    s.cameraHeight   = 2.0f;                                        // the ceiling is only 2.42 m high

    // interactables: makeInteractable(object index, object, range, view angle, camera offset from its centre, animation)
    // Own range, angle and camera spot each. Ranges are short (1.4-1.6 m) because the room is small and full,
    // so "Press E" only shows when you stand right at one object. Animation types used here: translation, swing (rotation), colour, scale.
    // 1. food tray slides 1 m straight across the bed (tray 0.51 m high, mattress 0.47 m, so it passes over it)
    //    and stops with its post just outside the bed's edge, like a real overbed table.
    s.interactables.push_back(makeInteractable(6, s.objects[6], 1.6f, 30.0f, glm::vec3(0.0f),
                                               moveAnim(glm::vec3(0.0f, 0.0f, 1.0f), 1.0f), "Food tray"));
    s.interactables.back().camTarget = glm::vec3(-2.3f, 0.45f, -0.25f);                       // the tray over the bed
    s.interactables.back().camPos    = s.interactables.back().camTarget + glm::vec3(1.7f, 1.0f, -1.0f);   // from the foot side, a bit above
    s.interactables.push_back(makeInteractable(3, s.objects[3], 1.6f, 35.0f, glm::vec3(2.4f, 0.4f, 0.0f),
                                               moveAnim(glm::vec3(0.0f, 0.0f, 1.0f), 0.9f), "Privacy screen"));   // 2. privacy screen slides along
    s.interactables.back().sound = SOUND_CURTAIN;                  // NEW: it's a curtain, so the curtain sound plays
    s.interactables.push_back(makeInteractable(7, s.objects[7], 1.4f, 30.0f, glm::vec3(0.0f, 0.6f, 1.6f),
                                               swingAnim(30.0f), "Armchair"));                  // 3. armchair turns a little (30 degrees) and back
    s.interactables.push_back(makeInteractable(bulb, s.objects[bulb], 1.6f, 30.0f, glm::vec3(0.85f, 0.3f, 0.1f),
                                               colorAnim(glm::vec3(3.0f, 2.7f, 2.1f)), "Lamp"));        // 4. desk lamp turns on: the bulb glows and lights the room
    s.interactables.push_back(makeInteractable(cushion, s.objects[cushion], 1.4f, 30.0f, glm::vec3(-1.4f, 0.6f, 0.3f),
                                               scaleAnim(0.35f), "Cushion"));                              // 5. cushion puffs up 35% and back
    // camera ~2.3 m away and level with the monitor's middle, so the whole 1.3 m tall monitor fits in the view
    s.interactables.push_back(makeInteractable(5, s.objects[5], 1.5f, 30.0f, glm::vec3(2.25f, 0.1f, 0.3f),
                                               screenAlarmAnim(glm::vec3(2.5f, 0.15f, 0.15f)), "Heart monitor"));   // 6. heart monitor screens blink red (alarm)

    // Lighting matches the preview pictures (assets/models/sceneB/previews): neutral white room light.
    // (It used to be dim green; horror mode (H) still turns it dark, red and flickering.)
    // 1. directional light: even ceiling light from above, a bit from -X, so the walls get different shades
    s.lights.dir.direction = glm::vec3(0.9f, -1.0f, 0.3f);
    s.lights.dir.ambient   = glm::vec3(0.32f, 0.32f, 0.34f);          // high ambient: nothing goes black indoors
    s.lights.dir.diffuse   = glm::vec3(0.52f, 0.52f, 0.54f);          // neutral, very slightly cool white
    s.lights.dir.specular  = glm::vec3(0.2f);

    // 2. point lights: four soft white lamps (attenuation 1 / 0.09 / 0.032 from the Lab 5 table)
    // FROM: Lab 5 6_multiple_lights.cpp (pointLightPositions[]: one position per point light)
    glm::vec3 pointLightPositions[NR_POINT_LIGHTS] = {
        glm::vec3(-2.9f, 0.85f, -0.6f),   // just in front of the desk lamp's bulb (it brightens when the lamp is on)
        glm::vec3( 1.8f, 1.8f,  -0.5f),   // over the sofa corner
        glm::vec3(-1.8f, 1.8f,   0.4f),   // over the bed
        glm::vec3( 0.8f, 1.8f,   1.6f)    // by the door
    };
    for (int i = 0; i < NR_POINT_LIGHTS; i++) {
        s.lights.points[i].constant  = 1.0f;
        s.lights.points[i].linear    = 0.09f;
        s.lights.points[i].quadratic = 0.032f;
        s.lights.points[i].ambient   = glm::vec3(0.02f);
        s.lights.points[i].diffuse   = glm::vec3(0.22f, 0.23f, 0.26f);
        s.lights.points[i].specular  = glm::vec3(0.3f);
        s.lights.points[i].position  = pointLightPositions[i];
    }

    // 3. spot light: flashlight, a bit narrower and warm (soft, the room is already lit)
    s.lights.spot.cutOffDeg      = 10.0f;
    s.lights.spot.outerCutOffDeg = 15.0f;
    s.lights.spot.constant  = 1.0f;
    s.lights.spot.linear    = 0.09f;
    s.lights.spot.quadratic = 0.032f;
    s.lights.spot.ambient   = glm::vec3(0.0f);
    s.lights.spot.diffuse   = glm::vec3(0.5f, 0.48f, 0.38f);
    s.lights.spot.specular  = glm::vec3(0.5f);
}

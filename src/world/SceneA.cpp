
#include "SceneA.h"
#include "ModelLibrary.h"

void loadSceneA(Scene& s) {
    s.name = "Hospital Corridor";
    s.clearColor = glm::vec3(0.02f, 0.02f, 0.04f);                  // almost black


    s.objects.push_back(makeObject(getModel("corridor"), glm::vec3(0.0f), 0.0f, 1.0f, -0.05f));      // [0]
    s.objects[0].fixedInPlace = true;                               // horror mode must not swing the walls
    s.bounds = { -1.4f, 1.4f, -9.6f, 9.6f };                        // a bit inside the walls
    s.sceneMin = glm::vec3(-1.9f, 0.0f, -10.2f);                    // whole corridor, for Top/Front/Side
    s.sceneMax = glm::vec3(1.9f, 3.05f, 10.2f);
    s.viewCutaway = glm::vec3(0.22f, 0.1f, 0.22f);                  // side: one wall, top: ceiling, front: end wall
    s.spawn = glm::vec3(0.0f, 0.0f, 6.0f);                          // start of the corridor, 3.6 m from the end wall so the
                                                                    // third person camera (3.5 m behind) has room and follows at once
    // z=10 start -> z=-10 end
    //player at z=6
    s.spawnYaw = -90.0f;                                            // looking down the corridor 

                                    //model, position,rotation about y, scale
    s.objects.push_back(makeObject(getModel("elevator"),          glm::vec3( 1.593f, 0.0f, -4.400f), 0.0f, 1.0f));  // [1] right wall
    s.objects.push_back(makeObject(getModel("hospital_door"),     glm::vec3(-1.800f, 0.0f,  1.500f), 0.0f, 1.0f));  // [2] pivot = hinge
    s.objects.push_back(makeObject(getModel("wheelchair"),        glm::vec3(-1.094f, 0.0f,  6.432f), 0.0f, 1.0f));  // [3]
    s.objects.push_back(makeObject(getModel("stretcher"),         glm::vec3(-1.268f, 0.0f,  4.696f), 0.0f, 1.0f));  // [4]
    s.objects.push_back(makeObject(getModel("benches"),           glm::vec3( 1.322f, 0.0f,  3.732f), 0.0f, 1.0f));  // [5]
    s.objects.push_back(makeObject(getModel("trash_can"),         glm::vec3( 1.377f, 0.0f,  1.060f), 0.0f, 1.0f));  // [6]
    s.objects.push_back(makeObject(getModel("sanitizer_station"), glm::vec3(-1.394f, 0.0f,  0.783f), 0.0f, 1.0f));  // [7]
    s.objects.push_back(makeObject(getModel("fire_extinguisher"), glm::vec3( 1.547f, 0.0f, -6.368f), 0.0f, 1.0f));  // [8]

    
    int lid = (int)s.objects.size();                                // to know where the lid is 
    s.objects.push_back(makeObject(getModel("trash_can_lid"),     glm::vec3( 1.377f + 0.255f, 0.0f, 1.060f), 0.0f, 1.0f, 0.677f));
    s.objects[6].fixedInPlace = true;                               // horror mode: the can and its lid must not sway apart
    s.objects[lid].fixedInPlace = true;

    //makeInteractable(object index, object, range, view angle, camera offset, animation, name)
    // range is how close the player should be 
    // where the camera goes durin interaction
    

    s.interactables.push_back(makeInteractable(2, s.objects[2], 2.5f, 35.0f, glm::vec3(2.5f, 0.25f, 0.4f),
                                               swingAnim(85.0f), "Door"));                      // 1. door swings open into the corridor
    s.interactables.back().sound = SOUND_DOOR;                      
    s.interactables.push_back(makeInteractable(3, s.objects[3], 2.5f, 35.0f, glm::vec3(2.0f, 0.7f, 0.9f),
                                               moveAnim(glm::vec3(1.0f, 0.0f, 0.0f), 0.8f), "Wheelchair"));   // 2. wheelchair slides out and back
    // 3. fire extinguisher is picked up: it rises ~0.9 m and comes 0.45 m towards you 
  
    s.interactables.push_back(makeInteractable(8, s.objects[8], 2.0f, 35.0f, glm::vec3(-1.2f, 0.25f, 0.3f),
                                               liftAnim(glm::vec3(-0.5f, 1.0f, 0.0f), 1.0f, 15.0f), "Fire extinguisher"));
    s.interactables.push_back(makeInteractable(lid, s.objects[lid], 2.0f, 40.0f, glm::vec3(-1.1f, 0.7f, 0.3f),
                                               swingAnim(-70.0f, glm::vec3(0.0f, 0.0f, 1.0f)), "Trash can")); // 4. lid opens (turns around Z)

    // 5. op board 
    int board = (int)s.objects.size();
    s.objects.push_back(makeObject(nullptr, glm::vec3(-1.62f, 1.675f, 5.1f), 0.0f, 1.0f));   // centre of the board (no model = y kept)
    s.objects[board].fixedInPlace = true;
    s.interactables.push_back(makeInteractable(board, s.objects[board], 1.8f, 40.0f, glm::vec3(1.3f, 0.0f, 0.0f),
                                               holdAnim(), "Notice board"));
    s.interactables.back().showsChart = true;

    // 1. directional light overhead light similar to the sun/moon in lab 5
    s.lights.dir.direction = glm::vec3(0.9f, -1.0f, 0.3f);
    s.lights.dir.ambient   = glm::vec3(0.32f, 0.32f, 0.33f);          // high ambient: nothing goes black indoors
    s.lights.dir.diffuse   = glm::vec3(0.55f, 0.55f, 0.53f);          // neutral white
    s.lights.dir.specular  = glm::vec3(0.2f);

    // 2. point lights similar to lab 5
    glm::vec3 pointLightPositions[NR_POINT_LIGHTS] = {
        glm::vec3(0.0f, 2.0f,  7.5f),     // near the start of the corridor
        glm::vec3(0.0f, 2.0f,  2.5f),     // over the benches
        glm::vec3(0.0f, 2.0f, -2.5f),     // by the hospital door
        glm::vec3(0.0f, 2.0f, -7.5f)      // near the EXIT doors
    };   // one lamp every 5 m, a bit under the ceiling (lower = no bright spot on the ceiling)
    for (int i = 0; i < NR_POINT_LIGHTS; i++) {
        // the point lights are the same as in lab 5, but with a cooler colour
        // Fading with distance: constant, linear, quadratic
        //How much light: ambient, diffuse, specular
        s.lights.points[i].constant  = 1.0f;
        s.lights.points[i].linear    = 0.09f;
        s.lights.points[i].quadratic = 0.032f;
        s.lights.points[i].ambient   = glm::vec3(0.02f);
        s.lights.points[i].diffuse   = glm::vec3(0.22f, 0.23f, 0.26f);   // soft cool fluorescent glow
        s.lights.points[i].specular  = glm::vec3(0.3f);
        s.lights.points[i].position  = pointLightPositions[i];
    }

    // 3. spot light: the player's flashlight 
    s.lights.spot.cutOffDeg      = 12.5f;                             // Lab 5 inner angle
    s.lights.spot.outerCutOffDeg = 17.5f;                             // Lab 5 uses 15; 17.5 gives a softer edge
    s.lights.spot.constant  = 1.0f;
    s.lights.spot.linear    = 0.09f;
    s.lights.spot.quadratic = 0.032f;
    s.lights.spot.ambient   = glm::vec3(0.0f);
    s.lights.spot.diffuse   = glm::vec3(0.5f);                        // softer white beam 
    s.lights.spot.specular  = glm::vec3(0.5f);
}

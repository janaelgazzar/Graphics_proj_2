// Game.cpp
// FROM: Project 1 Game.cpp (the idea: one file with init / update / draw for the whole game)
// FROM: Lab 5 6_multiple_lights.cpp + Model Loading main.cpp render loop
//       (use shader -> set view, projection, viewPos, lights -> for each object set its model matrix and draw)
// NEW: the update order (keys -> player -> horror -> interactions -> camera layers) and the 2D pass on top
#include <glad/glad.h>
#include "Game.h"
#include "Config.h"
#include "Input.h"
#include "Shader.h"
#include "Text.h"
#include "ModelLibrary.h"
#include "SceneManager.h"
#include "Player.h"
#include "Camera.h"
#include "CameraViews.h"
#include "CameraTransition.h"
#include "LightManager.h"
#include "InteractionSystem.h"
#include "HorrorMode.h"
#include "UIRenderer.h"
#include "ViewButtons.h"
#include "HUD.h"
#include "PauseMenu.h"
#include "Sound.h"

static Shader* lightingShader = nullptr;    // made in initGame (a Shader needs OpenGL to exist first)
static float stepTimer = 0.0f;              // time until the next footstep sound
static bool wasHittingWall = false;         // was the player against a wall last frame?

void initGame() {
    lightingShader = new Shader(SHADER_DIR "lighting.vert", SHADER_DIR "lighting.frag");   // build the 3D shader
    initUI();                                                // 2D rectangles for the buttons
    initText(ASSET_DIR "fonts/roboto.ttf", 48);              // font (Project 1 text code; Roboto = plain, readable, free to share)
    initSound();                                             // bonus sounds (silent if files are missing)
    playMusic();
    loadAllModels();                                         // load every model once, before the loop (lab rule)

    player.model = getModel("player");                       // the player's model
    if (!player.model) {                                     // TEMP: no player model yet, a small backpack stands in
        player.model = getModel("test_backpack");
        player.scale = 0.3f;
    }

    initScenes();                                            // fill both rooms and put the player in room A
}

static void changeScene(int index) {
    cancelInteraction(activeScene());                        // stop anything playing in the old room
    switchScene(index);                                      // go to the new room (player to its start point)
    playSoundEffect(SOUND_SCENE);
}

void updateGame(float dt) {
    // ---- 0. pause menu (FROM: Project 1 StateManager: while paused only the menu updates, the game is frozen) ----
    if (keyPressed(GLFW_KEY_ESCAPE)) togglePause();          // Esc opens / closes the pause menu
    if (gamePaused) {
        updatePauseMenu();                                   // only the menu buttons work
        return;                                              // skip everything below = the game is frozen
    }

    // ---- 1. one-shot keys ----
    if (keyPressed(KEY_SCENE_1)) changeScene(0);             // 1 = room A (any time, any order)
    if (keyPressed(KEY_SCENE_2)) changeScene(1);             // 2 = room B
    if (keyPressed(KEY_HORROR)) toggleHorror();              // H = horror on/off, any room, any time
    if (!interactionBusy()) updateViewButtons();             // T/F/G/P + mouse clicks (not during an interaction)

    Scene& scene = activeScene();                            // the room we are in

    // ---- 2. player (frozen while an interaction plays) ----
    if (!interactionBusy()) {
        bool hitWall = updatePlayer(dt, scene.bounds, scene.moveSpeed);       // W/A/S/D + arrows, stay inside the walls
        bool walking = keyHeld(KEY_FORWARD) || keyHeld(KEY_BACKWARD) || keyHeld(KEY_LEFT) || keyHeld(KEY_RIGHT);
        stepTimer -= dt;
        if (walking && stepTimer <= 0.0f) {                  // a footstep every 0.45 seconds while walking
            playSoundEffect(SOUND_STEP);
            stepTimer = 0.45f;
        }
        if (hitWall && !wasHittingWall)                      // only the moment we hit the wall (like keyPressed),
            playSoundEffect(SOUND_WALL);                     // so pushing against it doesn't repeat the sound
        wasHittingWall = hitWall;                            // remember for next frame
    }

    // ---- 3. objects: horror first, then interactions (so an interaction wins on the same object) ----
    updateHorror(dt, scene);
    updateInteractions(dt, scene);
    updateLights(dt);                                        // + / - lamp brightness

    // ---- 4. camera, in layers ----
    updateCamera();                                          // a) follow the player (first / third person)
    applyCameraView(scene);                                  // b) Top / Front / Side replace it
    updateCameraTransition(dt);                              // c) during an interaction: blend towards the object

    // FROM: Lab 5 6_multiple_lights.cpp (spotLight.position = camera.Position, spotLight.direction = camera.Front)
    // flashlight (spot light) = at the player's eyes, pointing where they look
    scene.lights.spot.position = player.position + glm::vec3(0.0f, EYE_HEIGHT, 0.0f);
    scene.lights.spot.direction = playerLookDir();
}

void drawGame(int fbWidth, int fbHeight) {
    Scene& scene = activeScene();
    glm::vec3 bg = scene.clearColor;                          // room's background colour
    if (horrorOn) bg = bg * 0.5f + glm::vec3(0.08f, 0.0f, 0.0f);   // horror: darker and red
    glClearColor(bg.r, bg.g, bg.b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);       // clear colours AND depth (3D needs the depth clear)

    float aspect = (fbHeight > 0) ? (float)fbWidth / (float)fbHeight : 1.0f;   // width / height of the window

    // ---- 3D pass ----
    Shader& shader = *lightingShader;
    shader.use();                                             // draw with the lighting shader
    shader.setMat4("projection", getProjectionMatrix(aspect));   // camera -> screen (perspective or ortho)
    shader.setMat4("view", getViewMatrix());                     // world -> camera
    shader.setVec3("viewPos", cameraPos);                        // for the shiny highlights
    shader.setFloat("material.shininess", 32.0f);                // Lab 5 value

    SceneLights lights = scene.lights;                        // a COPY, so horror never changes the real values
    // NEW: a lamp that is switched on (its tint goes above 1 = glowing) also lights the room with its point light
    if (scene.lampObject >= 0) {
        float glow = scene.objects[scene.lampObject].tint.r - 1.0f;          // 0 = off, up to 2 = fully on
        if (glow > 0.0f) lights.points[scene.lampLight].diffuse += glm::vec3(1.0f, 0.85f, 0.6f) * (0.6f * glow);   // warm light
    }
    if (horrorOn) applyHorrorToLights(lights);
    uploadLights(shader, lights);                             // all 3 light types

    drawScene(scene, shader);                                 // floor + every object
    bool showPlayer = cameraMode == THIRD_PERSON              // third person: see the player
                   || currentView != VIEW_NORMAL              // Top / Front / Side: see the player
                   || camPhase != CAM_IDLE;                   // camera flying to an object: it left the head
    if (showPlayer) drawPlayer(shader);

    // ---- 2D pass on top ----
    beginUI();                                                // depth off, blending on
    drawViewButtons();                                        // the 4 required buttons
    drawHUD();                                                // text
    if (gamePaused) drawPauseMenu();                          // on top of everything (the frozen game shows through)
    endUI();                                                  // back to 3D settings
}

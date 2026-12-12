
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

static Shader* lightingShader = nullptr;    //pointer bec a shader needs opengl first so we make it fel initGame msh hena
static float stepTimer = 0.0f;              //wa2t le7ad el footstep el gaya
static bool wasHittingWall = false;  //kan 5abat fel wall last frame? 3shan el sound yeshta8al once bas

void initGame() {
    lightingShader = new Shader(SHADER_DIR "lighting.vert", SHADER_DIR "lighting.frag");   //build el 3d shader men el 2 files
    initUI();          //2d rectangles lel buttons
    initText(ASSET_DIR "fonts/roboto.ttf", 48);       //loads text
    initSound();      //sounds. law file msh mawgood silent bas no crash
    playMusic();//bg music
    loadAllModels();      //load kol el models once abl el loop (lab rule)

    player.model = getModel("player");   //el doctor model
    if (!player.model) {       //law msh la2yeeno use backpack makano
        player.model = getModel("test_backpack");
        player.scale = 0.3f;//backpack kbeer so asa8ar
    }

    initScenes();  //fill el 2 rooms we put el player fe room A
}

static void changeScene(int index) {//static = used fel file da bas
    cancelInteraction(activeScene());       //stop ay interaction shaghala fel old room
    switchScene(index);        //go lel room el gdeeda. player goes to its start point
    playSoundEffect(SOUND_SCENE);//scene change sound
}

void updateGame(float dt) {
    // pause menu like project 1 state manager: lama paused el menu bas updates el game frozen
    if (keyPressed(GLFW_KEY_ESCAPE)) togglePause();   //esc opens/closes el menu
    if (gamePaused) {
        updatePauseMenu();         //el menu buttons bas sha8ala
        return;   //skip kol el ta7t so el game frozen
    }

    //keys pressed once
    if (keyPressed(KEY_SCENE_1)) changeScene(0);    //1 = room A ay wa2t
    if (keyPressed(KEY_SCENE_2)) changeScene(1);    //2 = room B
    if (keyPressed(KEY_HORROR)) toggleHorror();   //H horror on/off
    if (!interactionBusy()) updateViewButtons();  //T F G P + mouse clicks. msh during interaction

    Scene& scene = activeScene();     //el room ely e7na feeha. & = el real one msh copy

    //player frozen lama interaction sha8al
    if (!interactionBusy()) {
        bool hitWall = updatePlayer(dt, scene.bounds, scene.moveSpeed);  //wasd + arrows we stay gowa el walls. returns true law 5abat
        bool walking = keyHeld(KEY_FORWARD) || keyHeld(KEY_BACKWARD) || keyHeld(KEY_LEFT) || keyHeld(KEY_RIGHT);//ay move key held
        stepTimer -= dt;//count down
        if (walking && stepTimer <= 0.0f) {     //footstep kol 0.45 sec while walking
            playSoundEffect(SOUND_STEP);
            stepTimer = 0.45f;//restart el timer
        }
        if (hitWall && !wasHittingWall)    //awel frame bas ely 5abat feeh (zay keyPressed)
            playSoundEffect(SOUND_WALL);   //so law fedelt pushing el sound msh bey repeat
        wasHittingWall = hitWall;         //remember lel frame el gay
    }

    // objects horror el awel then interactions so el interaction wins law same object
    updateHorror(dt, scene);
    updateInteractions(dt, scene);
    updateLights(dt);        //+ / - lamp brightness

    //cam in layers kol wa7ed fo2 ely ablo replaces it
    updateCamera();         //a follow el player first/third person
    applyCameraView(scene);    //b top/front/side replace it
    updateCameraTransition(dt);        //c during interaction cam blends to el object

    scene.lights.spot.position = player.position + glm::vec3(0.0f, EYE_HEIGHT, 0.0f);//fe 3eny. feet + eye height
    scene.lights.spot.direction = playerLookDir();//points fein ma babos incl up/down
}

void drawGame(int fbWidth, int fbHeight) {//show it kol frame. fbWidth/fbHeight = window size in px
    Scene& scene = activeScene();//el room e7na feeha
    glm::vec3 bg = scene.clearColor;      //bg colour of el room
    if (horrorOn) bg = bg * 0.5f + glm::vec3(0.08f, 0.0f, 0.0f);   //horror: half darker + shwayet red
    glClearColor(bg.r, bg.g, bg.b, 1.0f);//colour to clear with
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);       //clear colours we depth. 3d needs depth clear or old frame blocks thi sframes objects

    float aspect = (fbHeight > 0) ? (float)fbWidth / (float)fbHeight : 1.0f;   //width/height for no stetching. law height 0 (minimized) use 1 so no divide by 0

    //3d pass
    Shader& shader = *lightingShader;//* gets el shader men el pointer
    shader.use();       //draw with el lighting shader
    shader.setMat4("projection", getProjectionMatrix(aspect));   //cam to screen. perspective or ortho
    shader.setMat4("view", getViewMatrix());    //world to cam
    shader.setVec3("viewPos", cameraPos);   //cam pos lel shiny spots
    shader.setFloat("material.shininess", 32.0f);      //lab 5 value

    SceneLights lights = scene.lights;    //copyy so horror never changes el real values
    //lamp switched on (tint > 1 means glowing) also lights el room with its point light
    if (scene.lampObject >= 0) {//-1 = room mafeehash lamp
        float glow = scene.objects[scene.lampObject].tint.r - 1.0f;  //0 = off le 2 = fully on
        if (glow > 0.0f) lights.points[scene.lampLight].diffuse += glm::vec3(1.0f, 0.85f, 0.6f) * (0.6f * glow);   //add warm yellowish light lel point light bta3ha
    }
    if (horrorOn) applyHorrorToLights(lights);//horror flicker we red 3al copy bas
    uploadLights(shader, lights);     //send el 3 light types lel shader

    drawScene(scene, shader);    //floor + kol object
    bool showPlayer = cameraMode == THIRD_PERSON    //third person shoof el player
                   || currentView != VIEW_NORMAL   //top/front/side shoof el player
                   || camPhase != CAM_IDLE;     //cam flying lel object so it left el head
    if (showPlayer) drawPlayer(shader);//first person no so el body msh bey block el cam

    //2d pass fo2 el 3d
    beginUI();          //depth off blending on so its aboev
    drawViewButtons();    //el 4 required buttons
    drawHUD();       //text
    if (gamePaused) drawPauseMenu();  //fo2 kol 7aga. frozen game shows through
    endUI();    //back to 3d settings
}

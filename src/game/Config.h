#pragma once
// Config.h: every number and key of the game lives here, so we change it in ONE place
// FROM: Project 1 Config.h (the idea: one file of constants)
// FROM: Lab 4 Lab4Camera.cpp top of file (MOVE_SPEED, ARROW_TURN_SPEED = 90, START_FOV = 45, NEAR_PLANE, FAR_PLANE)

#define GLFW_INCLUDE_NONE        // we only want GLFW's key names here, not its OpenGL header (glad brings that)
#include <GLFW/glfw3.h>          // gives us GLFW_KEY_W, GLFW_KEY_E, ...

// ---------- window ----------
const int   SCREEN_W = 1280;     // window width in pixels
const int   SCREEN_H = 720;      // window height in pixels

// ---------- player movement (Lab 4 constants) ----------
const float MOVE_SPEED   = 4.0f;   // units per second when holding W/A/S/D
const float TURN_SPEED   = 90.0f;  // degrees per second when holding the arrow keys
const float EYE_HEIGHT   = 1.6f;   // how high the eyes are above the feet (first person camera height)

// ---------- camera ----------
const float FOV          = 45.0f;  // field of view in degrees (Lab 4 START_FOV)
const float NEAR_PLANE   = 0.1f;   // closest thing the camera can see
const float FAR_PLANE    = 100.0f; // farthest thing the camera can see
// NEW: third person camera numbers (no lab has a third person camera)
const float TPS_DISTANCE = 3.5f;   // third person: how far behind the player the camera floats
const float TPS_HEIGHT   = 2.4f;   // third person: how high above the feet the camera floats

// ---------- keys (one place to change them) ----------
const int KEY_FORWARD   = GLFW_KEY_W;      // walk forward
const int KEY_BACKWARD  = GLFW_KEY_S;      // walk backward
const int KEY_LEFT      = GLFW_KEY_A;      // step left
const int KEY_RIGHT     = GLFW_KEY_D;      // step right
const int KEY_INTERACT  = GLFW_KEY_E;      // interact with the nearest object
const int KEY_SCENE_1   = GLFW_KEY_1;      // go to scene A
const int KEY_SCENE_2   = GLFW_KEY_2;      // go to scene B
const int KEY_VIEW_TOP  = GLFW_KEY_T;      // Top view button
const int KEY_VIEW_FRONT= GLFW_KEY_F;      // Front view button
const int KEY_VIEW_SIDE = GLFW_KEY_G;      // Side view button
const int KEY_VIEW_PERSP= GLFW_KEY_P;      // Perspective button: toggles first person / third person
const int KEY_HORROR    = GLFW_KEY_H;      // horror mode on/off
const int KEY_LIGHT_UP  = GLFW_KEY_EQUAL;  // "+" key: lamp brighter
const int KEY_LIGHT_DOWN= GLFW_KEY_MINUS;  // "-" key: lamp dimmer

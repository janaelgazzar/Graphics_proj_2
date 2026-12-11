#pragma once
//like a file of constants

#define GLFW_INCLUDE_NONE  // only key names from glfw mesh opengl stuff and headers
#include <GLFW/glfw3.h>   // gives us GLFW_KEY_W GLFW_KEY_E we keda
const int   SCREEN_W = 1280; // window w in px
const int   SCREEN_H = 720;   //height
const float MOVE_SPEED   = 4.0f;//m/s zay lab 4 han x deltatime for distance 
const float TURN_SPEED   = 90.0f;  //deg/s when holding the arrows fa 4 is 360
const float EYE_HEIGHT   = 1.6f; //height of cam fel first person view like 1.6 metre
const float FOV          = 45.0f;  // how wide the camera sees in deg lab 4
const float NEAR_PLANE   = 0.1f;   // closest thing the camera can see(dont draw law a2rab men 10 cm ad not 0 for depth cal)
const float FAR_PLANE    = 100.0f; //farthest thing the camera can see(100 bas ourroom 20 )
const float TPS_DISTANCE = 3.5f;//lel third person how far behind us and high the camera is
const float TPS_HEIGHT   = 2.4f; 
const int KEY_FORWARD   = GLFW_KEY_W;// walk forward
const int KEY_BACKWARD  = GLFW_KEY_S;  
const int KEY_LEFT      = GLFW_KEY_A;  
const int KEY_RIGHT     = GLFW_KEY_D; 
const int KEY_INTERACT  = GLFW_KEY_E;// interaction
const int KEY_SCENE_1   = GLFW_KEY_1; //scene a
const int KEY_SCENE_2   = GLFW_KEY_2; //scene b
const int KEY_VIEW_TOP  = GLFW_KEY_T; 
const int KEY_VIEW_FRONT= GLFW_KEY_F;      
const int KEY_VIEW_SIDE = GLFW_KEY_G;      
const int KEY_VIEW_PERSP= GLFW_KEY_P;  //switch mabein perspective first person we third person
const int KEY_HORROR    = GLFW_KEY_H; // horror mode on we off
const int KEY_LIGHT_UP  = GLFW_KEY_EQUAL;  //+ to make lamp brighter
const int KEY_LIGHT_DOWN= GLFW_KEY_MINUS;  // - dalma aktar

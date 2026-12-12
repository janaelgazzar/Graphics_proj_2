#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>                                 
#include "Camera.h"
#include "Player.h"
#include "Config.h"
#include "SceneManager.h"                     

CameraMode cameraMode = THIRD_PERSON;
glm::vec3 cameraPos = glm::vec3(0.0f, 2.0f, 5.0f); //eye position
glm::vec3 cameraTarget = glm::vec3(0.0f);//the point the cam looks at
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f); //the up direction
glm::vec3 shakeOffset = glm::vec3(0.0f);//for horror
bool useOrtho = false; //true = orthographic, false = perspective
glm::vec2 orthoNeed = glm::vec2(10.0f);//the half-width and half-height the ortho camera needs to fit the room
float orthoNear = NEAR_PLANE;//the near plane for the ortho camera (el NEAR_PLANE = 0.1 w el FAR_PLANE = 100)

void toggleCameraMode() {
    cameraMode = (cameraMode == FIRST_PERSON) ? THIRD_PERSON : FIRST_PERSON;
}

void updateCamera() { //called every frame after the player moves 3ashan el camera t-follow el player
    useOrtho = false;                                       
    cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);                
    glm::vec3 head = player.position + glm::vec3(0.0f, EYE_HEIGHT, 0.0f);
    if (cameraMode == FIRST_PERSON) {
        cameraPos = head;                                   
        cameraTarget = head + playerLookDir();
    } else { //third person
        const Scene& scene = activeScene(); //current room
        const Boundaries& b = scene.bounds; //walls 
        float distance = scene.cameraDistance;//how far behind the player the camera floats
        glm::vec3 behind = player.position - playerFront() * distance;//behind the player
        while (distance > 0.3f && (behind.x < b.minX || behind.x > b.maxX || behind.z < b.minZ || behind.z > b.maxZ)) {
            distance -= 0.05f; //if the camera is outside the room, move it closer to the player until it's inside
            behind = player.position - playerFront() * distance;
        }
        cameraPos = behind + glm::vec3(0.0f, scene.cameraHeight, 0.0f);//raise the camera 
        cameraTarget = head + playerLookDir() * 2.0f;//look a bit ahead of the player
    }
}


glm::mat4 getViewMatrix() {
    return glm::lookAt(cameraPos + shakeOffset, cameraTarget + shakeOffset, cameraUp);// lookAt(eye, center, up) = view matrix
}

glm::mat4 getProjectionMatrix(float aspect) {
    if (useOrtho) {
        float halfH = std::max(orthoNeed.y, orthoNeed.x / aspect);//the height needed so that the width fits
        float halfW = halfH * aspect;
        return glm::ortho(-halfW, halfW, -halfH, halfH, orthoNear, FAR_PLANE);//makes a box shaped view
    }
    return glm::perspective(glm::radians(FOV), aspect, NEAR_PLANE, FAR_PLANE);//makes a pyramidal shaped view
}

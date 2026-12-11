#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include "Player.h"
#include "Input.h"
#include "Config.h"
#include "Texture.h"
#include "CameraViews.h"                              
#include "SceneManager.h"                              
Player player;                                     

const glm::vec3 WORLD_UP = glm::vec3(0.0f, 1.0f, 0.0f);   //up here is y
glm::vec3 playerFront() {//which way i face
    float yawRad = glm::radians(player.yaw);  // cos we sin work in radians fa deg to rad
    //angle to dir x cos z sin. 0 is 1,0,0 x 90 z 180-x. y 0 so we stay on ground mesh like lab
    return glm::normalize(glm::vec3(std::cos(yawRad), 0.0f, std::sin(yawRad)));
}    //directuonal length 1 so x speed get distance

glm::vec3 playerRight() {//anhy is my right
    return glm::normalize(glm::cross(playerFront(), WORLD_UP));   //right isfront x up from lab 4
}//cross gets dir 90 to both

glm::vec3 playerLookDir() {//where eyes look
    float yawRad = glm::radians(player.yaw);//left/right angle deg to rad
    float pitchRad = glm::radians(player.pitch);//up/down angle deg to rad
    glm::vec3 front;                            //lab 4 updateCameraVectors. empty dir we fill it
    front.x = std::cos(yawRad) * std::cos(pitchRad);//same as playerFront x bas x cos(pitch) lama abos fo2/ta7t more the dir points forwarrd a2al. shrink with tilt
    front.y = std::sin(pitchRad);//el far2 3an playerFront up +, down -, straight 0
    front.z = std::sin(yawRad) * std::cos(pitchRad);//same as x, looking straight up cos 90 0 so mafeesh forward khales
    return glm::normalize(front);//length 1. used by first person cam we flashlight msh walking
}

void placePlayer(glm::vec3 position, float yaw) {
    player.position = position; 
    player.yaw = yaw;  // face that way
    player.pitch = 0.0f;// look straight ahead
}
//hit wall?      s passes men last frame room bound and room walk speed
bool updatePlayer(float dt, const Boundaries& bounds, float moveSpeed) {
    float speed = moveSpeed * dt;//distance thsi frame.fps*s
    if (keyHeld(KEY_FORWARD))  player.position += playerFront() * speed; //w. frame num*m per frame is m/s
    if (keyHeld(KEY_BACKWARD)) player.position -= playerFront() * speed; //s
    if (keyHeld(KEY_RIGHT))    player.position += playerRight() * speed; //d
    if (keyHeld(KEY_LEFT))     player.position -= playerRight() * speed; //a

    float turn = TURN_SPEED * dt;// degrees this frame. 90/s *s this frame deg to turn this frame
    if (keyHeld(GLFW_KEY_LEFT))  player.yaw -= turn;      //arrows turn the view zay el lab
    if (keyHeld(GLFW_KEY_RIGHT)) player.yaw += turn;
    if (keyHeld(GLFW_KEY_UP))    player.pitch += turn;
    if (keyHeld(GLFW_KEY_DOWN))  player.pitch -= turn;
    if (player.pitch > 89.0f)  player.pitch = 89.0f;  //zay lab clamp before 90 bec lookup breaks at 90 
    if (player.pitch < -89.0f) player.pitch = -89.0f;

    player.position.y = 0.0f;  //floor dayman                           
    return clampToBounds(bounds, player.position); //stay in room. true law i was out aw hit it
}

//translate * rotate * scale matrix like lab 2
void drawPlayer(Shader& shader) {
    if (!player.model) return; //not loaded
    float size = player.scale;
    if (currentView == VIEW_FRONT) {//shrink eventhough ortho to show el movement
        const float D = 12.0f;   // aken cam 12 m odam room  
                                 //front                                  
        float depth = activeScene().sceneMax.z - player.position.z; //how far into the room i am 0 at the front side we grows going in
        if (depth < 0.0f) depth = 0.0f;//mab2ash odam this edge
        size *= D / (D + depth); //12/12 odam fa 1
    }                         //modet ptr so arrow mesh . //models low point
    float lift = -player.model->boxMin.y * size;  // raise it so the feet touch the floor
    // turn the body to face the walking direction law facing z needs 90-yaw around y
    float bodyAngle = 90.0f - player.yaw + player.modelYawOffset;//tany beta3 0 . law ana -z yaw -90 so 180 faces me z to -z
    glm::mat4 model = glm::mat4(1.0f);//identity no change
    model = glm::translate(model, player.position + glm::vec3(0.0f, lift, 0.0f));   // move to the player to floor 3
    model = glm::rotate(model, glm::radians(bodyAngle), WORLD_UP);    // face forward rot around y.matrix angle axis 2
    model = glm::scale(model, glm::vec3(size));      // size smaller lamaa b3ed fel front 1 
    shader.setMat4("model", model);//send matrix to shader.x corner of model so movement or keda applied to shole model
    shader.setVec3("tint", glm::vec3(1.0f));  // normal colours bec model colorx1
    shader.setVec3("screenTint", glm::vec3(1.0f));  //used for heart monitor and alarm thing.reset so dr doesnt glow with amp masaan
    bindNoShine(shader);//black texture no shine
    player.model->Draw(shader);
}

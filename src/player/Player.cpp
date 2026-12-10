// Player.cpp: Lab 4's camera movement, but it moves the PLAYER and stays on the ground
// FROM: Lab 4 Lab4Camera.cpp (processInput, updateCameraVectors, clampPitch, WORLD_UP), marked on each function below
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include "Player.h"
#include "Input.h"
#include "Config.h"
#include "Texture.h"
#include "CameraViews.h"                                 // NEW: currentView (Front view size trick)
#include "SceneManager.h"                                // NEW: activeScene(), the room's front edge

Player player;                                            // the real player variable

const glm::vec3 WORLD_UP = glm::vec3(0.0f, 1.0f, 0.0f);   // "up" in our world (Lab 4)

// FROM: Lab 4 updateCameraVectors (front from yaw); NEW: y forced to 0 so walking stays on the ground
glm::vec3 playerFront() {
    float yawRad = glm::radians(player.yaw);              // cos/sin work in radians
    // Lab 4 front vector but with y = 0, so W never makes you fly
    return glm::normalize(glm::vec3(std::cos(yawRad), 0.0f, std::sin(yawRad)));
}

// FROM: Lab 4 updateCameraVectors (g_cameraRight = normalize(cross(front, WORLD_UP)))
glm::vec3 playerRight() {
    return glm::normalize(glm::cross(playerFront(), WORLD_UP));   // Lab 4: right = front x up
}

// FROM: Lab 4 updateCameraVectors (whole function: front from yaw AND pitch)
glm::vec3 playerLookDir() {
    float yawRad = glm::radians(player.yaw);
    float pitchRad = glm::radians(player.pitch);
    glm::vec3 front;                                      // exactly Lab 4 updateCameraVectors
    front.x = std::cos(yawRad) * std::cos(pitchRad);
    front.y = std::sin(pitchRad);
    front.z = std::sin(yawRad) * std::cos(pitchRad);
    return glm::normalize(front);
}

// FROM: Lab 4 resetCamera (put back at a start position and angle)
void placePlayer(glm::vec3 position, float yaw) {
    player.position = position;                           // move there
    player.yaw = yaw;                                     // face that way
    player.pitch = 0.0f;                                  // look straight ahead
}

// FROM: Lab 4 processInput (W/S/A/D with speed = MOVE_SPEED * deltaTime, arrows change yaw/pitch) + clampPitch
// NEW: it moves player.position instead of g_cameraPos, and the boundary check at the end
bool updatePlayer(float dt, const Boundaries& bounds, float moveSpeed) {
    float speed = moveSpeed * dt;                         // distance this frame (time-based); NEW: each room has its own speed
    if (keyHeld(KEY_FORWARD))  player.position += playerFront() * speed;   // W
    if (keyHeld(KEY_BACKWARD)) player.position -= playerFront() * speed;   // S
    if (keyHeld(KEY_RIGHT))    player.position += playerRight() * speed;   // D
    if (keyHeld(KEY_LEFT))     player.position -= playerRight() * speed;   // A

    float turn = TURN_SPEED * dt;                         // degrees this frame
    if (keyHeld(GLFW_KEY_LEFT))  player.yaw -= turn;      // arrows turn the view (Lab 4)
    if (keyHeld(GLFW_KEY_RIGHT)) player.yaw += turn;
    if (keyHeld(GLFW_KEY_UP))    player.pitch += turn;
    if (keyHeld(GLFW_KEY_DOWN))  player.pitch -= turn;
    if (player.pitch > 89.0f)  player.pitch = 89.0f;      // Lab 4 clampPitch: at 90 lookAt breaks
    if (player.pitch < -89.0f) player.pitch = -89.0f;

    player.position.y = 0.0f;                             // always on the ground
    return clampToBounds(bounds, player.position);        // stay inside the room's walls
}

// FROM: Lab 2 (translate * rotate * scale model matrix)
// NEW: turning the body by (90 - yaw) so it faces the walking direction, lifting the feet onto the floor
void drawPlayer(Shader& shader) {
    if (!player.model) return;                            // no player model loaded yet
    // NEW: in the Front view (orthographic, so normally everything keeps its size) the player is drawn smaller
    // the further she is from the room's front side, like in a perspective picture. Only her size changes;
    // she stays exactly where she is. size = D / (D + depth) is how perspective shrinks things
    // (D = how far an imaginary camera would stand in front of the room).
    float size = player.scale;
    if (currentView == VIEW_FRONT) {
        const float D = 12.0f;                                            // imaginary camera 12 m in front
        float depth = activeScene().sceneMax.z - player.position.z;       // 0 at the front side, grows going in
        if (depth < 0.0f) depth = 0.0f;
        size *= D / (D + depth);                                          // corridor: ~0.75 at the start, ~0.4 at the far end
    }
    float lift = -player.model->boxMin.y * size;          // raise it so the feet touch the floor
    // turn the body to face the walking direction: a model facing +Z needs (90 - yaw) degrees around Y
    float bodyAngle = 90.0f - player.yaw + player.modelYawOffset;
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, player.position + glm::vec3(0.0f, lift, 0.0f));   // move to the player
    model = glm::rotate(model, glm::radians(bodyAngle), WORLD_UP);                  // face forward
    model = glm::scale(model, glm::vec3(size));                                     // size (smaller far away in the Front view)
    shader.setMat4("model", model);
    shader.setVec3("tint", glm::vec3(1.0f));              // normal colours
    shader.setVec3("screenTint", glm::vec3(1.0f));        // NEW: no screen colour either
    bindNoShine(shader);
    player.model->Draw(shader);
}

// LightManager.cpp
// FROM: Lab 5 6_multiple_lights.cpp render loop (every setVec3 / setFloat light line; here the 4 copies became a loop)
// NEW: lampBrightness and the + / - keys
#include "LightManager.h"
#include "Input.h"
#include "Config.h"
#include <string>

float lampBrightness = 1.0f;          // multiplies the point lights' diffuse colour

void updateLights(float dt) {
    if (keyHeld(KEY_LIGHT_UP))   lampBrightness += 1.0f * dt;   // hold + : brighter (time-based)
    if (keyHeld(KEY_LIGHT_DOWN)) lampBrightness -= 1.0f * dt;   // hold - : dimmer
    if (lampBrightness < 0.0f) lampBrightness = 0.0f;           // not below off
    if (lampBrightness > 3.0f) lampBrightness = 3.0f;           // not crazy bright
}

void uploadLights(Shader& shader, const SceneLights& L) {
    // directional light
    shader.setVec3("dirLight.direction", L.dir.direction);
    shader.setVec3("dirLight.ambient", L.dir.ambient);
    shader.setVec3("dirLight.diffuse", L.dir.diffuse);
    shader.setVec3("dirLight.specular", L.dir.specular);

    // point lights: same names as Lab 5 but in a loop, "pointLights[0].position", "pointLights[1].position" ...
    for (int i = 0; i < NR_POINT_LIGHTS; i++) {
        std::string n = "pointLights[" + std::to_string(i) + "].";   // don't forget the dot after the bracket
        shader.setVec3(n + "position", L.points[i].position);
        shader.setVec3(n + "ambient", L.points[i].ambient);
        shader.setVec3(n + "diffuse", L.points[i].diffuse * lampBrightness);    // the + / - keys change this
        shader.setVec3(n + "specular", L.points[i].specular * lampBrightness);
        shader.setFloat(n + "constant", L.points[i].constant);
        shader.setFloat(n + "linear", L.points[i].linear);
        shader.setFloat(n + "quadratic", L.points[i].quadratic);
    }

    // spot light
    shader.setVec3("spotLight.position", L.spot.position);
    shader.setVec3("spotLight.direction", L.spot.direction);
    shader.setVec3("spotLight.ambient", L.spot.ambient);
    shader.setVec3("spotLight.diffuse", L.spot.diffuse);
    shader.setVec3("spotLight.specular", L.spot.specular);
    shader.setFloat("spotLight.constant", L.spot.constant);
    shader.setFloat("spotLight.linear", L.spot.linear);
    shader.setFloat("spotLight.quadratic", L.spot.quadratic);
    shader.setFloat("spotLight.cutOff", glm::cos(glm::radians(L.spot.cutOffDeg)));        // shader compares cosines
    shader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(L.spot.outerCutOffDeg)));
}

// LightManager.cpp
// FROM: Lab 5 6_multiple_lights.cpp render loop (every setVec3 / setFloat light line, in the same order:
//       directional light, point lights 1-4, spot light). The values come from the scene instead of numbers in the code.
// NEW: lampBrightness and the + / - keys
#include "LightManager.h"
#include "Input.h"
#include "Config.h"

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

    // point light 1
    shader.setVec3("pointLights[0].position", L.points[0].position);
    shader.setVec3("pointLights[0].ambient", L.points[0].ambient);
    shader.setVec3("pointLights[0].diffuse", L.points[0].diffuse * lampBrightness);     // NEW: the + / - keys change this
    shader.setVec3("pointLights[0].specular", L.points[0].specular * lampBrightness);
    shader.setFloat("pointLights[0].constant", L.points[0].constant);
    shader.setFloat("pointLights[0].linear", L.points[0].linear);
    shader.setFloat("pointLights[0].quadratic", L.points[0].quadratic);

    // point light 2
    shader.setVec3("pointLights[1].position", L.points[1].position);
    shader.setVec3("pointLights[1].ambient", L.points[1].ambient);
    shader.setVec3("pointLights[1].diffuse", L.points[1].diffuse * lampBrightness);     // NEW: the + / - keys change this
    shader.setVec3("pointLights[1].specular", L.points[1].specular * lampBrightness);
    shader.setFloat("pointLights[1].constant", L.points[1].constant);
    shader.setFloat("pointLights[1].linear", L.points[1].linear);
    shader.setFloat("pointLights[1].quadratic", L.points[1].quadratic);

    // point light 3
    shader.setVec3("pointLights[2].position", L.points[2].position);
    shader.setVec3("pointLights[2].ambient", L.points[2].ambient);
    shader.setVec3("pointLights[2].diffuse", L.points[2].diffuse * lampBrightness);     // NEW: the + / - keys change this
    shader.setVec3("pointLights[2].specular", L.points[2].specular * lampBrightness);
    shader.setFloat("pointLights[2].constant", L.points[2].constant);
    shader.setFloat("pointLights[2].linear", L.points[2].linear);
    shader.setFloat("pointLights[2].quadratic", L.points[2].quadratic);

    // point light 4
    shader.setVec3("pointLights[3].position", L.points[3].position);
    shader.setVec3("pointLights[3].ambient", L.points[3].ambient);
    shader.setVec3("pointLights[3].diffuse", L.points[3].diffuse * lampBrightness);     // NEW: the + / - keys change this
    shader.setVec3("pointLights[3].specular", L.points[3].specular * lampBrightness);
    shader.setFloat("pointLights[3].constant", L.points[3].constant);
    shader.setFloat("pointLights[3].linear", L.points[3].linear);
    shader.setFloat("pointLights[3].quadratic", L.points[3].quadratic);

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

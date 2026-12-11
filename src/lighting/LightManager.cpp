#include "LightManager.h"
#include "Input.h"
#include "Config.h"

float lampBrightness = 1.0f;   // multiplies the point lights diffuse colour 1is normal brughtness

void updateLights(float dt) {
    if (keyHeld(KEY_LIGHT_UP))   lampBrightness += 1.0f * dt;   //+ held becomes brighter .sec since last frame hold for 1s adds 1
    if (keyHeld(KEY_LIGHT_DOWN)) lampBrightness -= 1.0f * dt; //3aks fo2
    if (lampBrightness < 0.0f) lampBrightness = 0.0f; //keep it men 0 le 3
    if (lampBrightness > 3.0f) lampBrightness = 3.0f;      
}

void uploadLights(Shader& shader, const SceneLights& L) {
    // directional light
    //name, value. look for unifrom (name in frag shader)and put the 3 nums in it. struct field men lights
    shader.setVec3("dirLight.direction", L.dir.direction);//x y z 
    shader.setVec3("dirLight.ambient", L.dir.ambient);// r g b 0 to 1
    shader.setVec3("dirLight.diffuse", L.dir.diffuse);
    shader.setVec3("dirLight.specular", L.dir.specular);

    //point light 1 like lab 5
    shader.setVec3("pointLights[0].position", L.points[0].position);
    shader.setVec3("pointLights[0].ambient", L.points[0].ambient);//no x so when 0 mesh pitch black
    shader.setVec3("pointLights[0].diffuse", L.points[0].diffuse * lampBrightness); //1 is normal
    shader.setVec3("pointLights[0].specular", L.points[0].specular * lampBrightness);
    shader.setFloat("pointLights[0].constant", L.points[0].constant);//single num mesh 3 values
    shader.setFloat("pointLights[0].linear", L.points[0].linear);
    shader.setFloat("pointLights[0].quadratic", L.points[0].quadratic);
    // 2
    shader.setVec3("pointLights[1].position", L.points[1].position);
    shader.setVec3("pointLights[1].ambient", L.points[1].ambient);
    shader.setVec3("pointLights[1].diffuse", L.points[1].diffuse * lampBrightness);    
    shader.setVec3("pointLights[1].specular", L.points[1].specular * lampBrightness);
    shader.setFloat("pointLights[1].constant", L.points[1].constant);
    shader.setFloat("pointLights[1].linear", L.points[1].linear);
    shader.setFloat("pointLights[1].quadratic", L.points[1].quadratic);
//3
    shader.setVec3("pointLights[2].position", L.points[2].position);
    shader.setVec3("pointLights[2].ambient", L.points[2].ambient);
    shader.setVec3("pointLights[2].diffuse", L.points[2].diffuse * lampBrightness);
    shader.setVec3("pointLights[2].specular", L.points[2].specular * lampBrightness);
    shader.setFloat("pointLights[2].constant", L.points[2].constant);
    shader.setFloat("pointLights[2].linear", L.points[2].linear);
    shader.setFloat("pointLights[2].quadratic", L.points[2].quadratic);

    //4
    shader.setVec3("pointLights[3].position", L.points[3].position);
    shader.setVec3("pointLights[3].ambient", L.points[3].ambient);
    shader.setVec3("pointLights[3].diffuse", L.points[3].diffuse * lampBrightness);     
    shader.setVec3("pointLights[3].specular", L.points[3].specular * lampBrightness);
    shader.setFloat("pointLights[3].constant", L.points[3].constant);
    shader.setFloat("pointLights[3].linear", L.points[3].linear);
    shader.setFloat("pointLights[3].quadratic", L.points[3].quadratic);

    //spot light
    shader.setVec3("spotLight.position", L.spot.position);
    shader.setVec3("spotLight.direction", L.spot.direction);
    shader.setVec3("spotLight.ambient", L.spot.ambient);
    shader.setVec3("spotLight.diffuse", L.spot.diffuse);
    shader.setVec3("spotLight.specular", L.spot.specular);
    shader.setFloat("spotLight.constant", L.spot.constant);
    shader.setFloat("spotLight.linear", L.spot.linear);
    shader.setFloat("spotLight.quadratic", L.spot.quadratic);
    shader.setFloat("spotLight.cutOff", glm::cos(glm::radians(L.spot.cutOffDeg)));//deg to rad for cod and shader compares cos for computation of.lightdir and spotdir
    shader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(L.spot.outerCutOffDeg)));//2 cosines cmpare direct (lab 5 way)
}

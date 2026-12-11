#pragma once
#include <glm/glm.hpp>
//data describes light then scenes fill light manager sends lel shader and frag uses
const int NR_POINT_LIGHTS = 4;    //like lab 5 4 point lights per room match the shadersone

struct DirLight { //shams masalan same dir le kolo bec infinitwly far. no pos
    glm::vec3 direction;  //way the light travels
    glm::vec3 ambient;  //little light fe kol 7eta so el shadows mesh pure black keda
    glm::vec3 diffuse;    // main colour of the light we brightness its a3la lama i face this light
    glm::vec3 specular;  // colour of the shiny spot
};

struct PointLight {    // lamp. fades lama neb3ed shines in all directions so no dir
    glm::vec3 position;
    float constant;  //no infinite brughtness close lel bulb  // attenuation how it gets weaker further 1.0/0.09/0.032 50 m like lab 5
    float linear;//steady fade
    float quadratic;//faster fade further i go
    glm::vec3 ambient;//same as fo2
    glm::vec3 diffuse;
    glm::vec3 specular;
};

struct SpotLight {   //flashlight
    glm::vec3 position;//where it is. lights a cone
    glm::vec3 direction;//points hwere
    float cutOffDeg;   // inner cone angle in deg send cos of itlel shader.gowa full brightness
    float outerCutOffDeg;   //outer cone angle.bw them it fades
    float constant;
    float linear;
    float quadratic;
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
};

struct SceneLights {  //kol lights of a room
    DirLight dir;//1 dir array of 4 point and 1 sot
    PointLight points[NR_POINT_LIGHTS];
    SpotLight spot;
};

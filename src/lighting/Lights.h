#pragma once
// Lights.h: the same fields as the structs in lighting.frag, so uploading is 1-to-1
// FROM: Lab 5 6_multiple_lights.cpp (the DirLight / PointLight / SpotLight structs of its fragment shader, copied to C++)
// NEW: SceneLights (one bundle per room) and the cone angles kept in degrees
#include <glm/glm.hpp>

const int NR_POINT_LIGHTS = 4;    // Lab 5: 4 point lights (must match #define NR_POINT_LIGHTS in lighting.frag)

struct DirLight {                 // sun / moon
    glm::vec3 direction;          // which way the light travels
    glm::vec3 ambient;            // light that is everywhere (so shadows are not pitch black)
    glm::vec3 diffuse;            // main colour of the light
    glm::vec3 specular;           // colour of the shiny spot
};

struct PointLight {               // lamp / fire
    glm::vec3 position;
    float constant;               // attenuation: 1.0 / 0.09 / 0.032 = reaches ~50 units (Lab 5 table)
    float linear;
    float quadratic;
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
};

struct SpotLight {                // flashlight / stage light
    glm::vec3 position;
    glm::vec3 direction;
    float cutOffDeg;              // inner cone angle in DEGREES (we send cos() of it to the shader)
    float outerCutOffDeg;         // outer cone angle in degrees
    float constant;
    float linear;
    float quadratic;
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
};

struct SceneLights {              // all the lights of one scene
    DirLight dir;
    PointLight points[NR_POINT_LIGHTS];
    SpotLight spot;
};

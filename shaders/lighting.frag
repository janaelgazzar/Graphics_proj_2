#version 330 core
// lighting.frag
// FROM: Lab 5 6_multiple_lights.cpp lightingFS (structs, CalcDirLight, CalcPointLight, CalcSpotLight, main: same code)
// FROM: Model Loading lab mesh.h (the sampler names material.texture_diffuse1 / texture_specular1)
// NEW: the tint uniform at the end (NR_POINT_LIGHTS = 4, the same as the lab)
out vec4 FragColor;                        // the final pixel colour

struct Material {
    sampler2D texture_diffuse1;            // the colour texture of the model (Mesh.h sets this name)
    sampler2D texture_specular1;           // the shine texture (black = not shiny)
    sampler2D texture_emissive1;           // NEW: glow map, used only as a "where are the screens" mask
    float shininess;                       // how small and sharp the shiny spot is
};

struct DirLight {                          // like the sun/moon: same direction everywhere, no position
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight {                        // like a lamp: has a position, gets weaker with distance
    vec3 position;
    float constant;                        // attenuation numbers (Lab 5 table)
    float linear;
    float quadratic;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct SpotLight {                         // like a flashlight: position + direction + cone
    vec3 position;
    vec3 direction;
    float cutOff;                          // cos of the inner cone angle (full brightness inside)
    float outerCutOff;                     // cos of the outer cone angle (fades to 0 here)
    float constant;
    float linear;
    float quadratic;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

#define NR_POINT_LIGHTS 4                  // Lab 5: 4 point lights (must match NR_POINT_LIGHTS in Lights.h)

in vec3 FragPos;                           // from lighting.vert
in vec3 Normal;
in vec2 TexCoords;

uniform vec3 viewPos;                      // camera position (for the shiny highlight)
uniform DirLight dirLight;
uniform PointLight pointLights[NR_POINT_LIGHTS];
uniform SpotLight spotLight;
uniform Material material;
uniform vec3 tint;                         // NEW: multiplies the final colour (1,1,1 = no change), used by interactions
uniform vec3 screenTint;                   // NEW: like tint, but only on the screens (where the glow map is bright)
uniform int  hasEmissive;                  // NEW: 1 = this mesh has a glow map (Mesh.h sets it)

vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir);
vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir);
vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir);

void main()
{
    vec3 norm = normalize(Normal);                     // normals must be length 1
    vec3 viewDir = normalize(viewPos - FragPos);       // from this pixel towards the camera
    // NOT IN THE LABS OR LEARNOPENGL (the lab line is only: vec3 norm = normalize(Normal);). To go back to the lab,
    // delete the next line. Then walls whose normals point out of the room show the wrong side lit.
    // NEW: two-sided lighting. Some models (the corridor) have normals pointing out of the room, so from
    // inside we see their back. Turn the normal towards the camera so the side we look at is lit correctly.
    if (dot(norm, viewDir) < 0.0) norm = -norm;

    vec3 result = CalcDirLight(dirLight, norm, viewDir);              // 1. directional light
    for (int i = 0; i < NR_POINT_LIGHTS; i++)                         // 2. point lights
        result += CalcPointLight(pointLights[i], norm, FragPos, viewDir);
    result += CalcSpotLight(spotLight, norm, FragPos, viewDir);       // 3. spot light

    // NOT IN THE LABS: LearnOpenGL's Lighting Maps chapter has an emission map (exercise), but here it is only a mask
    // that picks the screens. The lab way = colour the whole object with `tint` (Lab 2 u_Tint) and delete this block.
    if (hasEmissive == 1) {                            // NEW: colour only the screens (glow map bright there, black elsewhere)
        float screen = step(0.1, texture(material.texture_emissive1, TexCoords).r);
        result = mix(result, result * screenTint, screen);
    }
    FragColor = vec4(result * tint, 1.0);              // apply the tint, alpha 1 = solid
}

vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir)
{
    vec3 lightDir = normalize(-light.direction);                     // direction TOWARDS the light
    float diff = max(dot(normal, lightDir), 0.0);                    // diffuse: facing the light = bright
    vec3 reflectDir = reflect(-lightDir, normal);                    // light bouncing off the surface
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);   // specular: shiny spot
    vec3 ambient  = light.ambient  * vec3(texture(material.texture_diffuse1, TexCoords));
    vec3 diffuse  = light.diffuse  * diff * vec3(texture(material.texture_diffuse1, TexCoords));
    vec3 specular = light.specular * spec * vec3(texture(material.texture_specular1, TexCoords));
    return (ambient + diffuse + specular);
}

vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    vec3 lightDir = normalize(light.position - fragPos);             // from this pixel towards the lamp
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    float distance = length(light.position - fragPos);               // farther = darker
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
    vec3 ambient  = light.ambient  * vec3(texture(material.texture_diffuse1, TexCoords));
    vec3 diffuse  = light.diffuse  * diff * vec3(texture(material.texture_diffuse1, TexCoords));
    vec3 specular = light.specular * spec * vec3(texture(material.texture_specular1, TexCoords));
    ambient  *= attenuation;
    diffuse  *= attenuation;
    specular *= attenuation;
    return (ambient + diffuse + specular);
}

vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
    float theta = dot(lightDir, normalize(-light.direction));        // how far from the centre of the cone
    float epsilon = light.cutOff - light.outerCutOff;                // width of the soft edge
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);   // 1 inside, 0 outside, smooth between
    vec3 ambient  = light.ambient  * vec3(texture(material.texture_diffuse1, TexCoords));
    vec3 diffuse  = light.diffuse  * diff * vec3(texture(material.texture_diffuse1, TexCoords));
    vec3 specular = light.specular * spec * vec3(texture(material.texture_specular1, TexCoords));
    ambient  *= attenuation * intensity;
    diffuse  *= attenuation * intensity;
    specular *= attenuation * intensity;
    return (ambient + diffuse + specular);
}

#version 330 core
out vec4 FragColor;   // the final pixel colour.texture x all kinds of light

struct Material {//what the surface is made of 
    sampler2D texture_diffuse1;  // the colour texture of the model (Mesh.h sets this name)
    sampler2D texture_specular1;  // the shine texture black not shiny
    sampler2D texture_emissive1;     // glow map used only as a where are the screens mask.also b and w image bas white is where screens are heart mknitor
    float shininess;    // how small and sharp the shiny spot is.big num is small precise
};
//same as light.h
struct DirLight { //shams masalan same dir le kolo bec infinitwly far. no pos
    vec3 direction;  //way the light travels. x y z
    vec3 ambient;  //little light fe kol 7eta so el shadows mesh pure black keda. r g b 0 to 1
    vec3 diffuse;    // main colour of the light we brightness its a3la lama i face this light
    vec3 specular;  // colour of the shiny spot
};

struct PointLight {    // lamp. fades lama neb3ed shines in all directions so no dir
    vec3 position;
    float constant;  //no infinite brughtness close lel bulb. attenuation how it gets weaker further 1.0/0.09/0.032 50 m like lab 5
    float linear;//steady fade
    float quadratic;//faster fade further i go
    vec3 ambient;//same as fo2. no x lampBrightness so when 0 mesh pitch black
    vec3 diffuse;//light manager x lampBrightness abl ma yeb3ato hena (+/- keys). 1 is normal
    vec3 specular;//same x lampBrightness
};

struct SpotLight {   //flashlight
    vec3 position;//where it is. lights a cone
    vec3 direction;//points hwere
    float cutOff;   // inner cone already cos (light manager 3amalha). gowa full brightness
    float outerCutOff;   //outer cone also cos.bw them it fades
    float constant;
    float linear;
    float quadratic;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

#define NR_POINT_LIGHTS 4    //like lab 5 4 point lights per room match the lights.h one

in vec3 FragPos;   // from lighting.vert dol el matching inputs.where in room
in vec3 Normal;// faces fein
in vec2 TexCoords; //fein fel pic to read the colour
//uniform is valye sent abldraw and its the same le all px fel obj
uniform vec3 viewPos; // camera position only needed for specular bec shiny beta3 dpends ona an basa menein
uniform DirLight dirLight; //light manager fills it setVec3("dirLight.direction") el name lazem same as hena
uniform PointLight pointLights[NR_POINT_LIGHTS]; //pointLights[0] le [3] like lab 5 our 4 lamp array
uniform SpotLight spotLight; //flashlight. light manager sends it without lampBrightness so +/- msh bet8ayaro
uniform Material material;//texture and how shiny mesh binds pic to material tecture diffuse we keda
uniform vec3 tint;      //multiplies with the final colour 1,1,1 no change used by interactions
uniform vec3 screenTint;     //like tint but only on the screens where the glow map is bright
uniform int  hasEmissive;    //1 law this mesh has a glow map Mesh sets it

vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir);//implemented ta7t
vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir);
vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir);

void main()//run for every px
{
    vec3 norm = normalize(Normal);   // normals must be length 1
    vec3 viewDir = normalize(viewPos - FragPos);  // from this pixel towards the camera. target-start
    if (dot(norm, viewDir) < 0.0) norm = -norm;  // if normal facing away from the camera flip it. 0 90 -ve apart 1 same dir
//surface faces away from cam(baseen fe dahro)flip it to face us fa da ldded bec el coridor walls kano bara
    vec3 result = CalcDirLight(dirLight, norm, viewDir); //directional light
    for (int i = 0; i < NR_POINT_LIGHTS; i++)   //point lights
        result += CalcPointLight(pointLights[i], norm, FragPos, viewDir);
    result += CalcSpotLight(spotLight, norm, FragPos, viewDir);    //spot light all lights and colour

 if (hasEmissive == 1) {  // for monitor colour only the screens (glow map bright there black fel ba2y)
                //0 law x<0.1    read pic colour ffel px di                     red only
        float screen = step(0.1, texture(material.texture_emissive1, TexCoords).r);   //1 on the screen only
        result = mix(result, result * screenTint, screen);    //tint only where screen is 1.mix a and b t 0 is a 1 b
    }     //mix a b t.
    FragColor = vec4(result * tint, 1.0);  //vec4 add  alpha 1 is solid. final px colour
}

//inputs light = el moon men dirLight, normal = el px faces fein (already flipped fel main), viewDir men el px lel cam
vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir)//ashoof ad eh el moon lights a specific px. returns rgb
{
    vec3 lightDir = normalize(-light.direction);    //direction travels away men el moon so - to point towards it
    float diff = max(dot(normal, lightDir), 0.0);    //diffuse 1 lama faces el light 0 lama 90 or away. max 3ashan msh -ve.makes top lgiht side dark masalan
    vec3 reflectDir = reflect(-lightDir, normal);   //el light bounces off el surface zay mirror fe this direction
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);  //shiny spot law el bounce gay fe 3eny. pow makes it small and sharp
    vec3 ambient  = light.ambient  * vec3(texture(material.texture_diffuse1, TexCoords));//always on so shadows msh pure black. vec3 drops alpha
    vec3 diffuse  = light.diffuse  * diff * vec3(texture(material.texture_diffuse1, TexCoords));//main part light x ad eh faces it x txt colour
    vec3 specular = light.specular * spec * vec3(texture(material.texture_specular1, TexCoords));//shin spot bas only in el shine map white
    return (ambient + diffuse + specular);//phong el 3 together el moon's light 3ala el px returned lel main
}

//inputs light = one lamp pointLights[i], normal = el px faces fein, fragPos el px fein fel room, viewDir men el px lel cam
vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir)//ad eh one lamp lights el px. main calls it 4 times
{
    vec3 lightDir = normalize(light.position - fragPos);   //men el px lel lamp target-start. different le kol px
    float diff = max(dot(normal, lightDir), 0.0);//same as fo2
    vec3 reflectDir = reflect(-lightDir, normal);//same as fo2
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);//same as fo2
    float distance = length(light.position - fragPos);   //kam metre between el px wel lamp
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));//fade 1 orayeb smaller lama neb3ed. 1/0.09/0.032 lab 5
    vec3 ambient  = light.ambient  * vec3(texture(material.texture_diffuse1, TexCoords));//same 3 parts as fo2
    vec3 diffuse  = light.diffuse  * diff * vec3(texture(material.texture_diffuse1, TexCoords));
    vec3 specular = light.specular * spec * vec3(texture(material.texture_specular1, TexCoords));
    ambient  *= attenuation;//kol part darker lama ab3ed fa use el fade (distance applies le everything)
    diffuse  *= attenuation;
    specular *= attenuation;
    return (ambient + diffuse + specular);//this is lamp light main adds it lel result
}

//inputs light el flashlight spotLight, normal el px faces fein, fragPos el px fein fel room, viewDir men el px lel cam
vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir)//ad eh el flashlight lights el px. lamp + cone
{
    vec3 lightDir = normalize(light.position - fragPos);//men el px lel flashlight
    float diff = max(dot(normal, lightDir), 0.0);//same as lamp
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));//fades zay el lamp
    float theta = dot(lightDir, normalize(-light.direction));   //cos 1  el px fe nos el beam, smaller lama yekoon 3al gamb (closeness of px to nos el beam)
    float epsilon = light.cutOff - light.outerCutOff;   //width el soft edge bw inner and outer cone
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);   //1 gowa, 0 bara, smooth fel nos. clamp keeps it 0 to 1
    vec3 ambient  = light.ambient  * vec3(texture(material.texture_diffuse1, TexCoords));//same 3 parts
    vec3 diffuse  = light.diffuse  * diff * vec3(texture(material.texture_diffuse1, TexCoords));
    vec3 specular = light.specular * spec * vec3(texture(material.texture_specular1, TexCoords));
    ambient  *= attenuation * intensity;//fade with distance we 0 bara el cone so we get a circle.cutoff bara el cone
    diffuse  *= attenuation * intensity;
    specular *= attenuation * intensity;
    return (ambient + diffuse + specular);//flashlight's light lel main
}

// lighting.frag
//
// WHAT GOES HERE:
//   struct Material { sampler2D texture_diffuse1; sampler2D texture_specular1; float shininess; };
//   structs DirLight, PointLight, SpotLight; uniform dirLight, pointLights[NR_POINT_LIGHTS], spotLight, viewPos, tint.
//   CalcDirLight / CalcPointLight / CalcSpotLight (one function per type, Lab 5 ch.6), add results,
//   then FragColor = vec4(result * tint, 1.0).
//
// WHY:
//   Requirement: 'Lighting must be calculated in your shaders' + 3 types visible on textured models.
//   The sampler names MUST be material.texture_diffuse1 / material.texture_specular1 because mesh.h sets those names.
//   (The lab model.frag used a bare texture_diffuse1; that only worked because unit 0 is the default.)
//   If a model has no specular map, the specular sampler reads black = no shine, which is fine.
//
// LEARN IT FROM:
//   Lab 5 ch.4 lighting maps + ch.5 + ch.6 6_multiple_lights.cpp fragment shader + lab model.frag
//   learnopengl.com/Lighting/Multiple-lights

// LightManager.cpp
//
// WHAT GOES HERE:
//   upload(): shader.setVec3("dirLight.direction", ...), "pointLights[i].position" ... (loop with to_string(i),
//   don't forget the dot after the bracket), "spotLight.cutOff" = glm::cos(glm::radians(12.5f)),
//   "spotLight.outerCutOff" = glm::cos(glm::radians(17.5f)), "viewPos" = camera position.
//   Spotlight as flashlight: position = camera pos, direction = camera front.
//   Light change: keys raise/lower diffuse or swap colour, AND/OR automatic: colour.r = sin(time*2.0), g = sin(time*0.7),
//   b = sin(time*1.3); diffuse = colour*0.5, ambient = diffuse*0.2.
//
// WHY:
//   Requirement: 'Light sources change their color intensities using keyboard keys, or automatically'.
//   The automatic version is literally the Materials chapter example in Lab 5.
//   Attenuation table: use 1.0 / 0.09 / 0.032 (range 50) like the lab, or 0.35 / 0.44 for a small lamp.
//
// LEARN IT FROM:
//   Lab 5 ch.3 (sin(glfwGetTime()) colours), ch.5 (attenuation table, cutOff), ch.6 (uniform names)
//   learnopengl.com/Lighting/Multiple-lights

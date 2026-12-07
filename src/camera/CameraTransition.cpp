// CameraTransition.cpp
//
// WHAT GOES HERE:
//   update(dt): t += dt / duration; pos = glm::mix(startPos, endPos, t); target = glm::mix(startTarget, endTarget, t);
//   then feed pos/target into lookAt. HOLDING while the animation plays, then RETURNING with start/end swapped.
//
// WHY:
//   glm::mix is the same 'mix' you used in the textures lab (mix two values by a factor), just on positions.
//   Moving smoothly with deltaTime looks much better than jumping.
//
// LEARN IT FROM:
//   Lab 5 textures recap (mix) - learnopengl.com/Getting-started/Camera

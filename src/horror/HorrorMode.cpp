// HorrorMode.cpp
//
// WHAT GOES HERE:
//   When on, all 3 required parts:
//   1) CAMERA: camera.shakeOffset = small vec3 from sin(time*25)*0.03 and cos(time*31)*0.02 (added to the eye in lookAt).
//   2) LIGHTS: multiply light diffuse by a flicker (e.g. 0.3 + 0.7*abs(sin(time*13))*random), turn the
//      dirLight darker/red, sway the spotlight direction slowly.
//   3) OBJECTS: some SceneObjects rotate/slide/scale slowly on their own (reuse Animations, very low speed).
//   When turned off: shakeOffset = 0, lights back to normal values, objects reset().
//
// WHY:
//   Every effect is a time-based change of something you already have: the lookAt eye (Lab 4),
//   light colours (Lab 5 ch.3), object transforms (Lab 2).
//
// LEARN IT FROM:
//   Lab 4 lookAt - Lab 5 ch.3 animated light colour - Lab 2 transforms

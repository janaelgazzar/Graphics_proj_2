// Camera.cpp
//
// WHAT GOES HERE:
//   First person: eye = player.position + (0, eyeHeight, 0); target = eye + player look direction (with pitch).
//   Third person: eye = player.position - front*distance + (0, height, 0) (over the shoulder);
//   target = player head. Hide nothing: the upper body must be visible.
//   view = glm::lookAt(eye + shakeOffset, target, up);
//   projection = glm::perspective(glm::radians(fov), aspect, 0.1f, 100.0f).
//
// WHY:
//   lookAt(eye, target, up) is all you need for both modes; only the eye/target change.
//   Third person is not a separate LearnOpenGL page, it is just a different eye position.
//
// LEARN IT FROM:
//   Lab 4 lines ~520-525 (lookAt) and perspective - learnopengl.com/Getting-started/Camera ('LookAt')

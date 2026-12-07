// Player.cpp
//
// WHAT GOES HERE:
//   update(dt): speed = moveSpeed * dt.
//   front on the ground = normalize(cos(yaw), 0, sin(yaw)) -> Y is 0 so W does not make you fly;
//   right = normalize(cross(front, worldUp)).
//   W/S: position +-= front*speed, A/D: +-= right*speed, arrows: yaw/pitch += turnSpeed*dt, pitch clamped to +-89.
//   Then Boundaries.clamp(position).
//   draw(shader): model matrix = translate(position) * rotate(yaw) * scale, so the body faces where you walk.
//
// WHY:
//   This is Lab 4 processInput almost line by line, except it moves the player and keeps Y = 0
//   (LearnOpenGL calls this an 'FPS camera' that stays on the ground).
//
// LEARN IT FROM:
//   Lab 4 processInput (lines ~384-402) + clampPitch - learnopengl.com/Getting-started/Camera (exercise: FPS camera)

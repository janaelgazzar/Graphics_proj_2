// Animations.cpp
//
// WHAT GOES HERE:
//   ROTATE: extraRotation.y += speed*dt (fan, door hinge).
//   TRANSLATE: offset = dir * sin(time) (drawer slides, lift moves).
//   SCALE: extraScale = 1 + 0.3*sin(time) (pulsing).
//   COLOR: tint = mix(white, red, 0.5+0.5*sin(time)) or switch on a lamp (also raise that point light).
//   reset(): copy the start values back into the SceneObject.
//
// WHY:
//   Lab 2 did all of these on a 2D shape with offsetX, glm::rotate, 'pulse' and u_Tint. Same idea, 3D object.
//   The tint reaches the shader as a uniform, exactly like u_Tint in Lab 2.
//
// LEARN IT FROM:
//   Lab 2 main.cpp (offsetX, pulse, u_Tint) - learnopengl.com/Getting-started/Transformations

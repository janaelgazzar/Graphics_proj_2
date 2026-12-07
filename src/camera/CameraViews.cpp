// CameraViews.cpp
//
// WHAT GOES HERE:
//   Use the scene's sceneMin/sceneMax: center = (min+max)/2, size = max-min.
//   TOP:   eye = center + (0, high, 0), target = center, up = (0,0,-1)   <- up cannot be (0,1,0) when looking straight down
//   FRONT: eye = center + (0, 0, far), target = center, up = (0,1,0)
//   SIDE:  eye = center + (far, 0, 0), target = center
//   Projection: glm::ortho with half-height = half the scene size (Lab 4 orthoHalfHeight) so the WHOLE room fits,
//   or perspective with the camera far enough.
//   PERSPECTIVE button: back to NORMAL and toggle FIRST_PERSON <-> THIRD_PERSON.
//   Player movement keeps running in every view (only the camera changes).
//
// WHY:
//   Lab 4 is exactly this: lookAt + ortho vs perspective with an adjustable half-height.
//   Note on up vector: Lab 4 comments explain lookAt breaks when front is parallel to up.
//
// LEARN IT FROM:
//   Lab 4 Lab4Camera.cpp (ortho/perspective switch, orthoHalfHeight) - learnopengl.com/Getting-started/Coordinate-Systems

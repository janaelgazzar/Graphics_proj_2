// GameTime.cpp  (not Time.h: on Windows that name hides the system <time.h> and breaks the build)
//
// WHAT GOES HERE:
//   update(): currentFrame = glfwGetTime(); deltaTime = currentFrame - lastFrame; lastFrame = currentFrame.
//
// WHY:
//   Three lines, but every moving thing multiplies by deltaTime, so it is worth its own file.
//
// LEARN IT FROM:
//   Lab 4 main loop (line ~508 of Lab4Camera.cpp)

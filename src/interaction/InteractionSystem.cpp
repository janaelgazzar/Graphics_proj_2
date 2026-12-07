// InteractionSystem.cpp
//
// WHAT GOES HERE:
//   Every frame: loop over the current scene's interactables, keep the closest one where canInteract() is true
//   -> HUD shows 'Press E'. On keyPressed(E) with a candidate: start its animation + CameraTransition, block
//   player movement. When the animation finishes: reset the object, camera returns, movement unblocked.
//
// WHY:
//   Requirement: pressing E outside range must do nothing; after interaction everything goes back to normal.
//
// LEARN IT FROM:
//   Lab 3 (one-shot key press) - Project 1 Game update flow

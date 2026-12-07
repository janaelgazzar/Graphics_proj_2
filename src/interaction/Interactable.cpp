// Interactable.cpp
//
// WHAT GOES HERE:
//   canInteract(player):
//     toObj = object->position - player.position
//     distance ok:  glm::length(toObj) <= range
//     angle ok:     glm::dot(normalize(player.front), normalize(toObj)) >= cos(radians(maxAngleDeg))
//   Both must be true, otherwise E does nothing.
//
// WHY:
//   This is the SAME math as the spotlight in Lab 5: theta = dot(...) is a cosine, and inside the cone means
//   theta > cutOff where cutOff = cos(radians(angle)). Your player's view is a 'spotlight cone'.
//
// LEARN IT FROM:
//   Lab 5 page 7 'Spotlight' (theta > cutOff) - Lab 5 ch.2 dot product

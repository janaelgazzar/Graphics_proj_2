// SceneObject.h
//
// WHAT GOES HERE:
//   Model* model; glm::vec3 position, rotation (degrees per axis), scale; start values (copies) for reset;
//   animation extras: offset, extraRotation, extraScale, tint (vec3, default 1,1,1).
//
// WHY:
//   Requirement: 'Place each model using its own model matrix (translation, rotation, and scale)' and
//   'the object must return to its initial state'. Keeping the start values makes reset a simple copy.
//
// LEARN IT FROM:
//   Lab 2 (u_Transform built from translate/rotate/scale) - Model Loading main.cpp (model = translate ... scale)
//   learnopengl.com/Getting-started/Transformations

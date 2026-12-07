// lighting.vert
//
// WHAT GOES HERE:
//   #version 330 core (labs use 430; 330 is enough for the 3.3 requirement and works on Mac).
//   in: location 0 aPos, 1 aNormal, 2 aTexCoords (matches mesh.h Vertex order).
//   uniform model, view, projection.
//   out: FragPos = vec3(model * vec4(aPos,1)); Normal = mat3(transpose(inverse(model))) * aNormal; TexCoords.
//   gl_Position = projection * view * vec4(FragPos, 1).
//
// WHY:
//   The lab model.vert only passes TexCoords. Lighting also needs Normal and FragPos, so this is
//   model.vert + the Lab 5 ch.2 vertex shader merged. Normal matrix fixes normals for non-uniform scale.
//
// LEARN IT FROM:
//   Model Loading lab model.vert + Lab 5 ch.2 'Basic lighting' vertex shader - learnopengl.com/Lighting/Basic-Lighting

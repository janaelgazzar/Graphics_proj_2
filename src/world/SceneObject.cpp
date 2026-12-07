// SceneObject.cpp
//
// WHAT GOES HERE:
//   getModelMatrix(): model = translate(position + offset) * rotate(y) * rotate(x) * rotate(z) * scale(scale * extraScale).
//   draw(shader): shader.setMat4("model", ...), shader.setVec3("tint", tint), model->Draw(shader).
//
// WHY:
//   Order matters: scale first, then rotate, then translate, so in code you write translate * rotate * scale
//   (read right to left). Lab 2 shows what goes wrong when the order changes.
//
// LEARN IT FROM:
//   Lab 2 main.cpp lines ~163-175 - learnopengl.com/Getting-started/Transformations ('Combining matrices')

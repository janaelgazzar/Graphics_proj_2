// ModelLibrary.h
//
// WHAT GOES HERE:
//   Declare: load(name, path), get(name) -> Model&. Stores std::map<string, Model>.
//
// WHY:
//   The lab creates 'Model ourModel(...)' once BEFORE the render loop and never inside it. With 16+ models you
//   want one place that does that, and it lets you warn if a name is used twice (rule: no repeated models).
//
// LEARN IT FROM:
//   Model Loading PDF 'Model Rendering' (load before the loop)

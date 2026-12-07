// Game.cpp
//
// WHAT GOES HERE:
//   init(): build shaders, load models (before the loop), load both scenes, set sampler units once.
//   update(dt): keys -> scene switch -> view buttons -> horror -> player (unless interacting) -> interactions ->
//   animations -> lights -> camera.
//   render(): glClear(COLOR|DEPTH); lighting.use(); set view, projection, viewPos; LightManager.upload();
//   ground.draw; scene.draw; player.draw (skip in first person); then UI pass (depth off): buttons, HUD.
//
// WHY:
//   This is the Lab 5 / Model Loading render loop order: use shader -> set view/projection/viewPos/lights ->
//   for each object set model matrix and draw.
//
// LEARN IT FROM:
//   Lab 5 6_multiple_lights.cpp render loop - Model Loading lab main.cpp render loop

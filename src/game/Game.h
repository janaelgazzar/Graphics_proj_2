#pragma once
// Game.h: the main game, same three functions as Project 1 (init once, update + draw every frame)

void initGame();                       // once, after the window and OpenGL exist
void updateGame(float dt);             // every frame: keys, player, lights, camera
void drawGame(int fbWidth, int fbHeight);   // every frame: clear, set camera + lights, draw everything

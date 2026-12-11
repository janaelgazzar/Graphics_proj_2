#pragma once
//el game kolo 3 fns. main.cpp calls them

void initGame();    //once ba3d el window we opengl exist loads kol 7aga
void updateGame(float dt);             //kol frame: keys, player, lights, cam. dt = sec since last frame
void drawGame(int fbWidth, int fbHeight);   //kol frame: clear, cam + lights, draw kol 7aga. fb = window size in px

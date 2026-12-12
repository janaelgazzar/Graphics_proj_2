#pragma once
//opens with esc. buttons: volume - / +, music on/off, effects on/off, continue, quit (project 1)

extern bool gamePaused;      //true while el menu open (game frozen)

void togglePause();          //esc
void updatePauseMenu();      //button clicks (while paused bas)
void drawPauseMenu();        //draw fo2 el frozen game between beginUI/endUI

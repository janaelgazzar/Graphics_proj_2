#pragma once
// PauseMenu.h: opened with Esc during the game. Buttons: volume - / +, music on/off, effects on/off, continue, quit
// FROM: Project 1 PauseMenu.h + SoundMenu (both menus in one screen here)

extern bool gamePaused;      // true while the menu is open (the game is frozen)

void togglePause();          // Esc
void updatePauseMenu();      // button clicks (only while paused)
void drawPauseMenu();        // inside beginUI() / endUI(), on top of the frozen game

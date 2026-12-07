#pragma once
// GameTime.h  (not Time.h: on Windows that name hides the system <time.h> and breaks the build)
// deltaTime = seconds since the last frame, so movement is the same speed on every computer (Lab 4 deltaTime)

extern float deltaTime;   // seconds the last frame took (multiply every speed by this)
extern float totalTime;   // seconds since the game started (used for animations, flicker, sin waves)

void updateTime();        // call once at the start of every frame

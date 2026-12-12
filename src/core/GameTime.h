#pragma once
//GameTime.h msh Time.h 3ashan windows already has <time.h> we el name breaks el build
//deltaTime = sec since last frame so movement same speed 3ala kol pc (lab 4)

extern float deltaTime;   //sec el last frame took. multiply kol speed by it
extern float totalTime;   //sec since el game started

void updateTime();        //call once fel awel kol frame

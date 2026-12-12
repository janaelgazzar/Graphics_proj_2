#include <string>
#include "HUD.h"
#include "Text.h"
#include "UIRenderer.h"
#include "Colors.h"
#include "Config.h"
#include "Input.h"
#include "SceneManager.h"
#include "CameraViews.h"
#include "InteractionSystem.h"
#include "HorrorMode.h"
#include "LightManager.h"
#include "OperationChart.h"
#include "GameTime.h"

void drawHUD() {
    drawText(activeScene().name, 20.0f, SCREEN_H - 45.0f, 0.7f, WHITE);//room name top-left
    drawText(viewName(), 20.0f, SCREEN_H - 80.0f, 0.45f, TEXT_GREY);//camera view top-left

    //horror label
    if (horrorOn) {
        std::string label = "HORROR";
        float w = textWidth(label, 0.8f);
        drawText(label, SCREEN_W / 2.0f - w / 2, SCREEN_H - 130.0f, 0.8f, HORROR_RED);
    }

    //interaction prompt
    static float promptAlpha = 0.0f;//0 = invisible 1 = fully shown
    static std::string promptName;//remember the name of the object we are prompting for, so it doesn't flicker when the candidate changes
    bool showPrompt = !interactionBusy() && candidateInteractable != -1;//if we can interact with something, show the prompt
    if (showPrompt) promptName = activeScene().interactables[candidateInteractable].name;
    promptAlpha += (showPrompt ? 1.0f : -1.0f) * deltaTime / 0.15f;//fade in/out over 0.15 seconds
    if (promptAlpha < 0.0f) promptAlpha = 0.0f;//clamp to 0..1
    if (promptAlpha > 1.0f) promptAlpha = 1.0f;
    if (promptAlpha > 0.0f) {//if we are showing the prompt, draw it
        std::string prompt = "Press E: " + promptName;//the text to show
        float w = textWidth(prompt, 0.6f);//width of the text in pixels
        float slide = (1.0f - promptAlpha) * 12.0f;//slide up from 12 pixels below when fading in
        glm::vec4 box = PANEL_DARK;  box.a *= promptAlpha;//dark box behind the text, with the same alpha as the text
        glm::vec4 ink = PROMPT_YELLOW; ink.a *= promptAlpha;//text colour, with the same alpha as the text
        drawRect(SCREEN_W / 2.0f, 110.0f - slide, w + 40.0f, 50.0f, box);//draw the dark box behind the text
        drawText(prompt, SCREEN_W / 2.0f - w / 2, 100.0f - slide, 0.6f, ink);//draw the text
    }

    //lamp brightness
    if (keyHeld(KEY_LIGHT_UP) || keyHeld(KEY_LIGHT_DOWN)) {
        std::string text = "Lamps: " + std::to_string((int)(lampBrightness * 100)) + "%";
        drawText(text, 20.0f, SCREEN_H - 115.0f, 0.45f, PROMPT_YELLOW);
    }

    //operation chart
    if (chartOpen(activeScene())) {
        drawOperationChart();
        return;
    }

   //controls reminder
    drawText("WASD move   Arrows look   E interact   1/2 rooms   H horror   +/- lamps   Esc pause",
             20.0f, 20.0f, 0.38f, TEXT_GREY);
}

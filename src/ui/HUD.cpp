// HUD.cpp
// FROM: Project 1 HUD.cpp (drawText calls at fixed screen positions)
// NEW: what it shows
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
    // top-left: which room and which view
    drawText(activeScene().name, 20.0f, SCREEN_H - 45.0f, 0.7f, WHITE);
    drawText(viewName(), 20.0f, SCREEN_H - 80.0f, 0.45f, TEXT_GREY);

    // top-middle: horror label
    if (horrorOn) {
        std::string label = "HORROR";
        float w = textWidth(label, 0.8f);
        drawText(label, SCREEN_W / 2.0f - w / 2, SCREEN_H - 130.0f, 0.8f, HORROR_RED);
    }

    // bottom-middle: the interaction prompt, ONLY when E would work.
    // NEW: it fades in/out and slides up a little (0.15 s) instead of popping on and off
    static float promptAlpha = 0.0f;                 // 0 = invisible, 1 = fully shown
    static std::string promptName;                   // kept while it fades out, after you walk away
    bool showPrompt = !interactionBusy() && candidateInteractable != -1;
    if (showPrompt) promptName = activeScene().interactables[candidateInteractable].name;
    promptAlpha += (showPrompt ? 1.0f : -1.0f) * deltaTime / 0.15f;
    if (promptAlpha < 0.0f) promptAlpha = 0.0f;
    if (promptAlpha > 1.0f) promptAlpha = 1.0f;
    if (promptAlpha > 0.0f) {
        std::string prompt = "Press E: " + promptName;   // say which object
        float w = textWidth(prompt, 0.6f);
        float slide = (1.0f - promptAlpha) * 12.0f;      // starts 12 px lower and rises into place
        glm::vec4 box = PANEL_DARK;  box.a *= promptAlpha;
        glm::vec4 ink = PROMPT_YELLOW; ink.a *= promptAlpha;
        drawRect(SCREEN_W / 2.0f, 110.0f - slide, w + 40.0f, 50.0f, box);   // dark box so the text is readable
        drawText(prompt, SCREEN_W / 2.0f - w / 2, 100.0f - slide, 0.6f, ink);
    }

    // while holding + / -: show the lamp brightness
    if (keyHeld(KEY_LIGHT_UP) || keyHeld(KEY_LIGHT_DOWN)) {
        std::string text = "Lamps: " + std::to_string((int)(lampBrightness * 100)) + "%";
        drawText(text, 20.0f, SCREEN_H - 115.0f, 0.45f, PROMPT_YELLOW);
    }

    // NEW: reading the notice board: the operation schedule on top of everything (no controls line under it)
    if (chartOpen(activeScene())) {
        drawOperationChart();
        return;
    }

    // bottom-left: controls
    drawText("WASD move   Arrows look   E interact   1/2 rooms   H horror   +/- lamps   Esc pause",
             20.0f, 20.0f, 0.38f, TEXT_GREY);
}

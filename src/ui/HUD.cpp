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

    // bottom-middle: the interaction prompt, ONLY when E would work
    if (!interactionBusy() && candidateInteractable != -1) {
        std::string prompt = "Press E: " + activeScene().interactables[candidateInteractable].name;   // NEW: say which object
        float w = textWidth(prompt, 0.6f);
        drawRect(SCREEN_W / 2.0f, 110.0f, w + 40.0f, 50.0f, PANEL_DARK);          // dark box so the text is readable
        drawText(prompt, SCREEN_W / 2.0f - w / 2, 100.0f, 0.6f, PROMPT_YELLOW);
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

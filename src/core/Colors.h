#pragma once
// Colors.h: one place for every UI colour (r, g, b, alpha: 1 = solid, 0 = see-through)
// FROM: Project 1 Colors.h (same idea: const glm::vec4 palette); NEW: the colours themselves
#include <glm/glm.hpp>

const glm::vec4 WHITE         (1.0f, 1.0f, 1.0f, 1.0f);
const glm::vec4 BLACK         (0.0f, 0.0f, 0.0f, 1.0f);
const glm::vec4 TEXT_GREY     (0.75f, 0.75f, 0.75f, 1.0f);    // small hint text
const glm::vec4 HORROR_RED    (0.85f, 0.08f, 0.08f, 1.0f);    // "HORROR" label
const glm::vec4 PROMPT_YELLOW (1.0f, 0.85f, 0.3f, 1.0f);      // "Press E" prompt

// buttons
const glm::vec4 BTN_FACE      (0.12f, 0.12f, 0.16f, 0.85f);   // button background (a bit see-through)
const glm::vec4 BTN_TEXT      (0.95f, 0.95f, 0.95f, 1.0f);    // button label
const glm::vec4 PANEL_DARK    (0.0f, 0.0f, 0.0f, 0.5f);       // half see-through box behind text

// all buttons (view buttons + pause menu): one shared look
const glm::vec4 VIEW_FACE     (0.04f, 0.06f, 0.09f, 0.80f);   // very dark, a bit see-through
const glm::vec4 VIEW_OUTLINE  (1.0f, 1.0f, 1.0f, 0.18f);      // faint white outline
const glm::vec4 UI_BLUE       (0.30f, 0.65f, 1.0f, 1.0f);     // hover / active colour, used by every button

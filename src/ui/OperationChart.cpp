// OperationChart.cpp
// FROM: Project 1 HUD.cpp (drawText at screen positions, drawRect behind the text)
// NEW: drawn to look like the board's texture (assets/models/sceneA/corridor/notice_board.png):
//      a grey frame, cork inside, and paper notes in white / yellow / blue / pink, each with a red pin
//      and grey ruled lines. Here every note is one operation.
#include <string>
#include <algorithm>             // std::min
#include "OperationChart.h"
#include "Text.h"
#include "UIRenderer.h"
#include "Colors.h"
#include "Config.h"

struct Operation {
    const char* time;
    const char* name;
    const char* room;
    const char* patient;
    const char* surgeon;
};

// the board's content (all names are made up). Change the text here; long text shrinks to fit its note.
const int NOTES = 6;
static const Operation operations[NOTES] = {
    { "08:00", "Appendectomy",        "OR 1", "Omar Hassan",   "Dr. Laila Mansour" },
    { "09:30", "Knee Replacement",    "OR 3", "Sara Adel",     "Dr. Karim Fawzy"   },
    { "11:00", "Cardiac Bypass",      "OR 2", "Youssef Nabil", "Dr. Mona Sherif"   },
    { "13:15", "Gallbladder Removal", "OR 1", "Nour Tarek",    "Dr. Ahmed Samir"   },
    { "15:00", "Spinal Fusion",       "OR 4", "Hana Mostafa",  "Dr. Tamer Ragab"   },
    { "17:30", "Tonsillectomy",       "OR 2", "Ali Kamal",     "Dr. Rania Helmy"   },
};

// colours picked from notice_board.png
const glm::vec4 FRAME_GREY (0.58f, 0.58f, 0.60f, 1.0f);
const glm::vec4 CORK       (0.66f, 0.48f, 0.30f, 1.0f);
const glm::vec4 PIN_RED    (0.80f, 0.15f, 0.15f, 1.0f);
const glm::vec4 LINE_COLOR (0.45f, 0.45f, 0.50f, 0.35f);   // faint ruled lines under the text
const glm::vec4 INK        (0.18f, 0.18f, 0.22f, 1.0f);    // dark text on the paper
const glm::vec4 INK_LIGHT  (0.40f, 0.40f, 0.46f, 1.0f);
const glm::vec4 SHADOW     (0.0f, 0.0f, 0.0f, 0.25f);
static const glm::vec4 paper[NOTES] = {
    glm::vec4(0.97f, 0.97f, 0.94f, 1.0f),   // white
    glm::vec4(0.98f, 0.94f, 0.65f, 1.0f),   // yellow
    glm::vec4(0.79f, 0.87f, 0.97f, 1.0f),   // light blue
    glm::vec4(0.97f, 0.79f, 0.80f, 1.0f),   // pink
    glm::vec4(0.98f, 0.94f, 0.65f, 1.0f),   // yellow
    glm::vec4(0.97f, 0.97f, 0.94f, 1.0f),   // white
};
// small offsets so the notes look pinned by hand, not in a perfect grid (like the texture)
static const float jitterX[NOTES] = { -8.0f, 10.0f, -4.0f,  6.0f, -10.0f,  4.0f };
static const float jitterY[NOTES] = {  6.0f, -6.0f, 10.0f, -8.0f,   4.0f, -2.0f };

const float NOTE_W = 270.0f, NOTE_H = 225.0f;

// writes one line on a note, shrinking it if it would not fit, with a ruled line under it
static void noteLine(const std::string& text, float left, float y, float maxScale, glm::vec4 color) {
    float scale = std::min(maxScale, (NOTE_W - 36.0f) / textWidth(text, 1.0f));   // fit inside the note
    drawText(text, left, y, scale, color);
    drawRect(left + (NOTE_W - 36.0f) / 2.0f, y - 6.0f, NOTE_W - 36.0f, 2.0f, LINE_COLOR);
}

static void drawNote(int i, float cx, float cy) {
    const Operation& op = operations[i];
    drawRect(cx + 5.0f, cy - 5.0f, NOTE_W, NOTE_H, SHADOW);          // shadow under the paper
    drawRect(cx, cy, NOTE_W, NOTE_H, paper[i]);                      // the paper
    drawRect(cx, cy + NOTE_H / 2.0f - 16.0f, 14.0f, 14.0f, PIN_RED); // the pin at the top

    float left = cx - NOTE_W / 2.0f + 18.0f;
    float y = cy + NOTE_H / 2.0f - 58.0f;
    noteLine(std::string(op.time) + "   " + op.room, left, y, 0.42f, INK_LIGHT);
    y -= 42.0f; noteLine(op.name,                         left, y, 0.52f, INK);
    y -= 40.0f; noteLine(std::string("Patient: ") + op.patient, left, y, 0.38f, INK);
    y -= 36.0f; noteLine(std::string("Surgeon: ") + op.surgeon, left, y, 0.38f, INK);
}

void drawOperationChart() {
    float cx = SCREEN_W / 2.0f, cy = SCREEN_H / 2.0f + 10.0f;

    // 1. the board: grey frame, cork inside
    drawRect(cx, cy, 990.0f, 600.0f, FRAME_GREY);
    drawRect(cx, cy, 960.0f, 570.0f, CORK);

    // 2. title on top of the frame
    std::string title = "OPERATION SCHEDULE";
    float tw = textWidth(title, 0.6f);
    drawRect(cx, cy + 300.0f + 26.0f, tw + 40.0f, 46.0f, PANEL_DARK);
    drawText(title, cx - tw / 2.0f, cy + 300.0f + 12.0f, 0.6f, WHITE);

    // 3. the notes: 3 columns x 2 rows
    for (int i = 0; i < NOTES; i++) {
        int col = i % 3, row = i / 3;
        float nx = cx + (col - 1) * 305.0f + jitterX[i];
        float ny = cy + (row == 0 ? 140.0f : -140.0f) + jitterY[i];
        drawNote(i, nx, ny);
    }

    // 4. how to close it
    std::string hint = "Press E to close";
    float hw = textWidth(hint, 0.42f);
    drawRect(cx, cy - 300.0f - 24.0f, hw + 30.0f, 34.0f, PANEL_DARK);
    drawText(hint, cx - hw / 2.0f, cy - 300.0f - 32.0f, 0.42f, PROMPT_YELLOW);
}

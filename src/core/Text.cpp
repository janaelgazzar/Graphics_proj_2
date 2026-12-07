// Text.cpp
// FROM: Project 1 Text.cpp (whole file: FreeType makes one texture per letter, then each letter is a small rectangle)
// NEW: the shaders moved to shaders/text.vert + text.frag and use the lab's Shader class instead of compiling by hand
#include <glad/glad.h>
#include <ft2build.h>                 // FreeType
#include FT_FREETYPE_H
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <map>
#include "Text.h"
#include "Shader.h"
#include "Config.h"

struct Character {
    unsigned int TextureID;           // the letter's picture on the GPU
    glm::ivec2   Size;                // width and height of the letter picture
    glm::ivec2   Bearing;             // how far the letter sits from the cursor and from the baseline
    unsigned int Advance;             // how far to move right before the next letter
};

static std::map<char, Character> Characters;   // one entry per letter
static unsigned int textVAO, textVBO;          // one rectangle, refilled for every letter
static Shader* textShader = nullptr;

void initText(const char* fontPath, int pixelSize) {
    textShader = new Shader(SHADER_DIR "text.vert", SHADER_DIR "text.frag");
    glm::mat4 projection = glm::ortho(0.0f, (float)SCREEN_W, 0.0f, (float)SCREEN_H);   // screen pixels, (0,0) bottom-left
    textShader->use();
    textShader->setMat4("projection", projection);

    FT_Library ft;
    if (FT_Init_FreeType(&ft)) {                                   // start FreeType
        std::cout << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;
        return;
    }
    FT_Face face;
    if (FT_New_Face(ft, fontPath, 0, &face)) {                     // open the .ttf file
        std::cout << "ERROR::FREETYPE: Failed to load font " << fontPath << std::endl;
        return;
    }
    FT_Set_Pixel_Sizes(face, 0, pixelSize);                        // font size
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);                         // letter pictures are 1 byte per pixel: no 4-byte rows

    for (unsigned char c = 0; c < 128; c++) {                      // the 128 basic characters
        if (FT_Load_Char(face, c, FT_LOAD_RENDER)) {               // FreeType draws the letter into a bitmap
            std::cout << "ERROR::FREETYPE: Failed to load Glyph" << std::endl;
            continue;
        }
        unsigned int texture;
        glGenTextures(1, &texture);                                // one texture per letter
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, face->glyph->bitmap.width, face->glyph->bitmap.rows,
                     0, GL_RED, GL_UNSIGNED_BYTE, face->glyph->bitmap.buffer);   // greyscale = red channel only
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);      // don't repeat letters
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        Character character = {
            texture,
            glm::ivec2(face->glyph->bitmap.width, face->glyph->bitmap.rows),
            glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top),
            static_cast<unsigned int>(face->glyph->advance.x)
        };
        Characters.insert(std::pair<char, Character>(c, character));   // remember the letter
    }
    glBindTexture(GL_TEXTURE_2D, 0);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);                         // back to the default for other textures
    FT_Done_Face(face);                                            // FreeType not needed anymore
    FT_Done_FreeType(ft);

    glGenVertexArrays(1, &textVAO);                                // one rectangle = 6 vertices x 4 floats
    glGenBuffers(1, &textVBO);
    glBindVertexArray(textVAO);
    glBindBuffer(GL_ARRAY_BUFFER, textVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);   // empty: filled for each letter
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void drawText(const std::string& text, float x, float y, float scale, glm::vec4 color) {
    if (!textShader) return;
    textShader->use();
    textShader->setVec3("textColor", glm::vec3(color));            // text colour
    textShader->setInt("text", 0);                                 // letter texture in unit 0
    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(textVAO);
    for (char c : text) {                                          // letter by letter
        Character ch = Characters[c];
        float xpos = x + ch.Bearing.x * scale;                     // where the letter's rectangle starts
        float ypos = y - (ch.Size.y - ch.Bearing.y) * scale;       // letters like g and p go below the line
        float w = ch.Size.x * scale;
        float h = ch.Size.y * scale;
        float vertices[6][4] = {                                   // 2 triangles: position xy + uv
            { xpos,     ypos + h,   0.0f, 0.0f },
            { xpos,     ypos,       0.0f, 1.0f },
            { xpos + w, ypos,       1.0f, 1.0f },
            { xpos,     ypos + h,   0.0f, 0.0f },
            { xpos + w, ypos,       1.0f, 1.0f },
            { xpos + w, ypos + h,   1.0f, 0.0f }
        };
        glBindTexture(GL_TEXTURE_2D, ch.TextureID);                // this letter's picture
        glBindBuffer(GL_ARRAY_BUFFER, textVBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);   // replace the rectangle's numbers
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        x += (ch.Advance >> 6) * scale;                            // move right (advance is in 1/64 pixels, >> 6 = / 64)
    }
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

float textWidth(const std::string& text, float scale) {
    float width = 0.0f;
    for (char c : text)                                            // add up every letter's advance
        width += (Characters[c].Advance >> 6) * scale;
    return width;
}

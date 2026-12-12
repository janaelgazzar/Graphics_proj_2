#include <glad/glad.h>
#include <ft2build.h>               
#include FT_FREETYPE_H
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <map>
#include "Text.h"
#include "Shader.h"
#include "Config.h"

struct Character {
    unsigned int TextureID;//the letter's picture on the GPU
    glm::ivec2   Size;//size of the letter picture
    glm::ivec2   Bearing;//how far the letter sits from the cursor and from the baseline
    unsigned int Advance;//how far to move right before the next letter
};

static std::map<char, Character> Characters;//a table where the key is the character and the value is its information
static unsigned int textVAO, textVBO;//one rectangle refilled for every letter
static Shader* textShader = nullptr;//a pointer to the shader that draws the letters

void initText(const char* fontPath, int pixelSize) {
    textShader = new Shader(SHADER_DIR "text.vert", SHADER_DIR "text.frag");//loads and compiles the shader that draws the letters
    glm::mat4 projection = glm::ortho(0.0f, (float)SCREEN_W, 0.0f, (float)SCREEN_H);//maps screen pixels to OpenGL coordinates 
    textShader->use(); //activate the shader
    textShader->setMat4("projection", projection);//sends the projection matrix to the shader 

    FT_Library ft;
    if (FT_Init_FreeType(&ft)) {//start FreeType
        std::cout << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;
        return;
    }
    FT_Face face;
    if (FT_New_Face(ft, fontPath, 0, &face)) {//open the font file
        std::cout << "ERROR::FREETYPE: Failed to load font " << fontPath << std::endl;
        return;
    }
    FT_Set_Pixel_Sizes(face, 0, pixelSize);//font size
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);//letter pictures are 1 byte per pixel

    for (unsigned char c = 0; c < 128; c++) {//loops through the 128 basic characters
        if (FT_Load_Char(face, c, FT_LOAD_RENDER)) {//FreeType draws the letter into a bitmap
            std::cout << "ERROR::FREETYPE: Failed to load Glyph" << std::endl;
            continue;
        }
        unsigned int texture;
        glGenTextures(1, &texture);//one texture per letter
        glBindTexture(GL_TEXTURE_2D, texture);//bind it
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, face->glyph->bitmap.width, face->glyph->bitmap.rows,//upload the letter's bitmap to the GPU
                     0, GL_RED, GL_UNSIGNED_BYTE, face->glyph->bitmap.buffer);//greyscale = red channel only
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);//don't repeat letters
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);//linear interpolation when shrinking the letter
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        Character character = {//store the letter's information in a struct
            texture,
            glm::ivec2(face->glyph->bitmap.width, face->glyph->bitmap.rows),//size of the letter picture
            glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top),//how far the letter sits from the cursor and from the baseline
            static_cast<unsigned int>(face->glyph->advance.x)//how far to move right before the next letter
        };
        Characters.insert(std::pair<char, Character>(c, character));//remember the letter
    }
    glBindTexture(GL_TEXTURE_2D, 0);//unbind the texture
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);//back to the default for other textures
    FT_Done_Face(face);//FreeType not needed anymore
    FT_Done_FreeType(ft);

    glGenVertexArrays(1, &textVAO);//one rectangle refilled for every letter
    glGenBuffers(1, &textVBO);
    glBindVertexArray(textVAO);//bind the rectangle
    glBindBuffer(GL_ARRAY_BUFFER, textVBO);//bind the rectangle's buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);//reserve space for 6 vertices with 4 floats each
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);//the rectangle's buffer has 4 floats per vertex
    glBindBuffer(GL_ARRAY_BUFFER, 0);//unbind the rectangle's buffer
    glBindVertexArray(0);
}

void drawText(const std::string& text, float x, float y, float scale, glm::vec4 color) {
    if (!textShader) return;//if the shader is not loaded, don't draw anything
    textShader->use();//activate the shader
    textShader->setVec3("textColor", glm::vec3(color));//text colour
    textShader->setInt("text", 0);//letter texture in unit 0
    glActiveTexture(GL_TEXTURE0);//activate texture unit 0
    glBindVertexArray(textVAO);//bind the rectangle
    for (char c : text) {//letter by letter
        Character ch = Characters[c];
        float xpos = x + ch.Bearing.x * scale;//where the letter's rectangle starts
        float ypos = y - (ch.Size.y - ch.Bearing.y) * scale;//letters like g and p go below the line
        float w = ch.Size.x * scale;//width of the letter's rectangle
        float h = ch.Size.y * scale;//height of the letter's rectangle
        //xpos=cursor + left gap
        //ypos=the bottom of the letter's rectangle
        float vertices[6][4] = {//two triangles forming the letter's rectangle
            { xpos,     ypos + h,   0.0f, 0.0f },//top left
            { xpos,     ypos,       0.0f, 1.0f },//bottom left
            { xpos + w, ypos,       1.0f, 1.0f },//bottom right
            { xpos,     ypos + h,   0.0f, 0.0f },//top left
            { xpos + w, ypos,       1.0f, 1.0f },//bottom right
            { xpos + w, ypos + h,   1.0f, 0.0f }//top right
        };
        glBindTexture(GL_TEXTURE_2D, ch.TextureID);//bind the letter's texture
        glBindBuffer(GL_ARRAY_BUFFER, textVBO);//bind the rectangle's buffer
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);//overwrite the rectangle's buffer with the letter's rectangle
        glBindBuffer(GL_ARRAY_BUFFER, 0);//unbind the rectangle's buffer
        glDrawArrays(GL_TRIANGLES, 0, 6);//draw the letter's rectangle
        x += (ch.Advance >> 6) * scale;//move the cursor to the right for the next letter
    }
    glBindVertexArray(0);//unbind the rectangle
    glBindTexture(GL_TEXTURE_2D, 0);//unbind the letter's texture
}

float textWidth(const std::string& text, float scale) {//returns the width of a string in pixels
    float width = 0.0f;
    for (char c : text)                                            
        width += (Characters[c].Advance >> 6) * scale;//adds up each letter's advance
    return width;
}

// Texture.cpp: stbi_load -> glTexImage2D -> mipmaps -> wrap/filter
// FROM: Model Loading lab model.h TextureFromFile() (the same loading steps) + learnopengl.com/Getting-started/Textures
#include <glad/glad.h>
#define STB_IMAGE_IMPLEMENTATION     // stb_image's code is compiled HERE, once for the whole project
#include "stb_image.h"
#include "Texture.h"
#include "Shader.h"
#include <iostream>

// small helper: upload pixels to a new texture with REPEAT wrapping (so the floor tiles) and mipmaps
static unsigned int uploadTexture(unsigned char* data, int width, int height, GLenum format) {
    unsigned int id;
    glGenTextures(1, &id);                         // make a new texture
    glBindTexture(GL_TEXTURE_2D, id);              // work on it
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);         // NOT IN THE LABS (Text Rendering chapter uses it): rows are tightly packed,
                                                   // otherwise RGB images whose width is not a multiple of 4 come out skewed
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);   // copy pixels to the GPU
    glGenerateMipmap(GL_TEXTURE_2D);               // smaller versions for far away
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);                 // uv above 1 repeats the image
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);   // far away: smooth with mipmaps
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);                 // close up: smooth (never a mipmap option here)
    return id;
}

unsigned int loadTexture(const char* path) {
    // no stbi_set_flip_vertically_on_load: models use aiProcess_FlipUVs instead, keep both the same
    int width, height, channels;
    unsigned char* data = stbi_load(path, &width, &height, &channels, 0);   // BACK TO THE LAB: 0 = keep the file's channels
    if (!data) {
        std::cout << "Texture failed to load: " << path << std::endl;
        return 0;                                  // 0 = "no texture", the caller can use a backup
    }
    GLenum format = GL_RGB;                        // FROM: Model Loading lab model.h (format follows the channel count)
    if (channels == 1)      format = GL_RED;
    else if (channels == 3) format = GL_RGB;
    else if (channels == 4) format = GL_RGBA;
    unsigned int id = uploadTexture(data, width, height, format);
    stbi_image_free(data);                         // free the CPU copy
    return id;
}

// FROM: Lab 5 6_multiple_lights.cpp makeContainerTexture() (the idea: make a texture's pixels in code instead of a file)
unsigned int makeCheckerTexture(float r, float g, float b) {
    const int size = 64;                           // 64x64 pixels
    unsigned char data[size * size * 3];           // 3 bytes (r,g,b) per pixel
    for (int y = 0; y < size; y++)
        for (int x = 0; x < size; x++) {
            bool dark = ((x / 32) + (y / 32)) % 2 == 0;      // 2x2 squares pattern
            float shade = dark ? 0.6f : 1.0f;                // dark squares are 60% bright
            unsigned char* p = &data[(y * size + x) * 3];
            p[0] = (unsigned char)(r * shade * 255);         // red
            p[1] = (unsigned char)(g * shade * 255);         // green
            p[2] = (unsigned char)(b * shade * 255);         // blue
        }
    return uploadTexture(data, size, size, GL_RGB);
}

// NEW: a 1x1 texture of one colour, for model parts that have a colour in the .mtl but no image
unsigned int makeColourTexture(float r, float g, float b) {
    unsigned char data[3] = { (unsigned char)(r * 255), (unsigned char)(g * 255), (unsigned char)(b * 255) };   // one pixel
    return uploadTexture(data, 1, 1, GL_RGB);
}

// NEW: a black "no shine" texture, so a model without a specular map doesn't borrow the previous model's one
unsigned int blackTexture() {
    static unsigned int id = 0;                    // static: made on the first call, reused after
    if (id == 0) {
        unsigned char data[3] = { 0, 0, 0 };       // one black pixel
        id = uploadTexture(data, 1, 1, GL_RGB);
    }
    return id;
}

void bindNoShine(Shader& shader) {
    glActiveTexture(GL_TEXTURE1);                  // texture unit 1
    glBindTexture(GL_TEXTURE_2D, blackTexture());  // black = no shine
    shader.setInt("material.texture_specular1", 1);   // the specular sampler reads unit 1
    glActiveTexture(GL_TEXTURE0);                  // back to unit 0
}

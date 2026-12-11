#include <glad/glad.h>//gl func
#define STB_IMAGE_IMPLEMENTATION // stb_images code compiled her once. define to include real code mesh just ehaders
#include "stb_image.h"//library read images
#include "Texture.h"
#include "Shader.h"
#include <iostream>//error messages

//upload px to a new txt with repeated wrapping floor tiles masalan
 //pixls as a list of bytes 0-255. 3 bytes for rgb tigether  image size in px   what each px conatins rgb or rgba or red masalan 1 wuth greyscale
static unsigned int uploadTexture(unsigned char* data, int width, int height, GLenum format) {//send px to gpu
    unsigned int id;
    glGenTextures(1, &id);  //make new texture
    glBindTexture(GL_TEXTURE_2D, id);  //use ek texture da now like picking it.normal pic 2d
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1); //rows are tightly packed so smt to avoid slanting.rgb law 5 px has 15 bytes mesh mul 4 which is the assumption
    //2d txt 0 full size level mipmap 0, format on gpu, w, h, 0 always 0 old leftover, format of our data, each value 1 byte 0-255, el px nafsaha
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data); //px to gpu copying
    glGenerateMipmap(GL_TEXTURE_2D);  //automatically make smapll version of image for far 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);  // uv fo2 1 repeats the image. x is s
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);//y is t like vertical
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); //if text smaller than its real size (e7na far).da bey blend mimap sizes to make it sooth
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); //bigger thsn real size blend neighborung px.mimaps only for smaller
    return id;
}

unsigned int loadTexture(const char* path) {//image to txt
    int width, height, channels;//image row top to bottom open gl oppostie bas we lfip fel assimp flipuvs
    unsigned char* data = stbi_load(path, &width, &height, &channels, 0); //open pic give its px and writes el var dol and 0 for keep channell no
    if (!data) {
        std::cout << "Texture failed to load: " << path << std::endl;
        return 0; //law no pic 0 hat mean no texture use backup
    }
    GLenum format = GL_RGB;                      
    if (channels == 1)      format = GL_RED;//greyscale
    else if (channels == 3) format = GL_RGB;
    else if (channels == 4) format = GL_RGBA;
    unsigned int id = uploadTexture(data, width, height, format);//send px to gpu
    stbi_image_free(data);     //delete cpu bec gpu has it 5alas
    return id;
}

unsigned int makeCheckerTexture(float r, float g, float b) {// make a textures px in code badal file
//zay lab 5 makeContainerTexture
    const int size = 64;   // 64x64 px pic and 3 byte per px
    unsigned char data[size * size * 3]; 
    for (int y = 0; y < size; y++)
        for (int x = 0; x < size; x++) {//row and column loop over each pixel
            bool dark = ((x / 32) + (y / 32)) % 2 == 0; //pick whihc half 0 or 1. calc even is 0 odd 1.==0 means px di fe dark square
            float shade = dark ? 0.6f : 1.0f;//dark squares 60% brightnrsss
            unsigned char* p = &data[(y * size + x) * 3];//where this px is.rows and 3 bytes so x3.point to awel byte the red
            p[0] = (unsigned char)(r * shade * 255); //write colour 0-1 but px to 255 so x them and shade for darkness
            p[1] = (unsigned char)(g * shade * 255);      
            p[2] = (unsigned char)(b * shade * 255);         
        }          //decimal to byte
    return uploadTexture(data, size, size, GL_RGB);//to gpu and get id
}
//e7teyaty
unsigned int makeColourTexture(float r, float g, float b) {//whole texture thats a pixel of the input colour law mtl bas no image
    unsigned char data[3] = { (unsigned char)(r * 255), (unsigned char)(g * 255), (unsigned char)(b * 255) };  // one pixel
    return uploadTexture(data, 1, 1, GL_RGB);
}

unsigned int blackTexture() {
    static unsigned int id = 0;   //keep value mabeinc alls
    if (id == 0) {
        unsigned char data[3] = { 0, 0, 0 }; // one black pixel
        id = uploadTexture(data, 1, 1, GL_RGB);
    }
    return id;
}

void bindNoShine(Shader& shader) {//put a models one bas law mafeesh use this fel specular
    glActiveTexture(GL_TEXTURE1);  //pick texture unit 1 fel gpu
    glBindTexture(GL_TEXTURE_2D, blackTexture());  //put blsacktexture feeha
    shader.setInt("material.texture_specular1", 1);   //specular sampler read men 1.int bec reads unit num mesh el id
    glActiveTexture(GL_TEXTURE0); // back to unit 0 el default
}

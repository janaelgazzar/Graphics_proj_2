#version 330 core
// text.frag
// FROM: Project 1 Text.cpp fragmentShaderSource (same code) / learnopengl.com/In-Practice/Text-Rendering
in vec2 TexCoords;
out vec4 color;

uniform sampler2D text;                    // the letter picture (only the red channel is used)
uniform vec3 textColor;                    // colour of the text

void main()
{
    vec4 sampled = vec4(1.0, 1.0, 1.0, texture(text, TexCoords).r);   // red value = how much of the letter is here -> alpha
    color = vec4(textColor, 1.0) * sampled;                          // colour it; outside the letter alpha is 0 (see-through)
}

#version 330 core

out vec4 FragColor;

uniform vec4 u_Color;                      // rectangle colour (alpha < 1 = see-through)
uniform float u_Highlight;                 // 0 = normal, 1 = fully yellow, in between = a bit yellow

void main()
{
    vec3 finalColor = mix(u_Color.rgb, vec3(1.0, 1.0, 0.0), u_Highlight);   // Lab 3: towards yellow
    FragColor = vec4(finalColor, u_Color.a);
}

#version 330 core   

// fragment shader for ALL 2D rectangles
// runs once per pixel inside the rectangle (after the GPU fills in the triangles)

out vec4 FragColor;            // output: this pixel's final colour (red, green, blue, alpha)

uniform vec4 u_Color;          // rectangle colour from drawRect, same for every pixel = one flat colour
                               // alpha (4th value) < 1 = see-through (blending is turned on in beginUI)
uniform float u_Highlight;     //hover highlight: 0 = normal colour, 1 = fully yellow
                               // (drawRect's default is 0 and no file passes another value, so it is always 0 now)

void main()
{
    // mix(a, b, t) = a*(1-t) + b*t  -> moves the colour towards yellow (1,1,0) by u_Highlight
    // .rgb = only red, green, blue (the alpha is kept separately below)
    vec3 finalColor = mix(u_Color.rgb, vec3(1.0, 1.0, 0.0), u_Highlight);

    // keep the original alpha so blending can make the box see-through:
    // screen = new * alpha + old * (1 - alpha)
    FragColor = vec4(finalColor, u_Color.a);
}

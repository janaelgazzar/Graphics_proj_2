#version 330 core   

// vertex shader for ALL 2D rectangles (buttons, HUD box, pause menu, chart)
// runs once per vertex: 6 times per rectangle (2 triangles)

layout (location = 0) in vec2 aPos;   // input per vertex from the VBO, attribute slot 0 (UIRenderer.cpp glVertexAttribPointer(0, 2, ...))
                                      // a corner of the 1x1 square centred on (0,0): values are -0.5 or 0.5

uniform mat4 u_Transform;             // same for all 6 vertices, sent from C++ (drawRect)
                                      // = ortho(0,1280,0,720) * translate(x,y) * scale(w,h)
                                      // scale makes it w x h pixels, translate moves its centre to (x,y),
                                      // ortho turns pixels into OpenGL's -1..+1 screen space

void main()
{
    // vec4(aPos, 0.0, 1.0): z = 0 because the UI is flat, w = 1 so the translate in the matrix works
    // gl_Position = built-in output every vertex shader must write: where this corner goes on screen
    gl_Position = u_Transform * vec4(aPos, 0.0, 1.0);
}

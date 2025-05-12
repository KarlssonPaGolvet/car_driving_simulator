#version 150

// Vertex position input
in vec3 in_Position;

// Uniforms
uniform mat4 mvp;        // Light-space projection-view matrix
uniform mat4 mdlMatrix;  // Model matrix

void main(void)
{
    // Transform vertex position from model space to light's clip space
    gl_Position = mvp * mdlMatrix * vec4(in_Position, 1.0);
}

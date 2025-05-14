#version 150

// Final color output
out vec4 out_Color;

// Texture coordinates from vertex shader
in vec2 texCoord;

// Skybox texture
uniform sampler2D texUnit;

void main(void)
{
    // Sample the 2D skybox texture using provided coordinates
    out_Color = texture(texUnit, texCoord);
}

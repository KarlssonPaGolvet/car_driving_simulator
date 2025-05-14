#version 150

// Output color
out vec4 out_Color;

// Texture and interpolated texCoord
uniform sampler2D tex;
in vec2 texCoord;

void main(void)
{
    // Sample the texture using interpolated coordinates
    out_Color = texture(tex, texCoord);
}

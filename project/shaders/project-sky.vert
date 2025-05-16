#version 150

// Vertex attributes
in vec3 in_Position;     // Vertex position
in vec2 inTexCoord;      // Texture coordinate

// Uniform matrices
uniform mat4 skyMatrix;         // View matrix
uniform mat4 projectionMatrix;  // Projection matrix

// Output to fragment shader
out vec2 texCoord;

void main(void)
{
    // Pass thropugh texture coordinate
    texCoord = inTexCoord;

    // Transform position 
    gl_Position = projectionMatrix * skyMatrix * vec4(in_Position, 1.0);
}

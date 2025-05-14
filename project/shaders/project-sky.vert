#version 150

// Vertex attributes
in vec3 in_Position;     // Vertex position in model space
in vec2 inTexCoord;      // Texture coordinate for skybox

// Uniform matrices
uniform mat4 skyMatrix;         // View matrix (rotation only, no translation)
uniform mat4 projectionMatrix;  // Projection matrix

// Output to fragment shader
out vec2 texCoord;

void main(void)
{
    // Pass texture coordinate to fragment shader
    texCoord = inTexCoord;

    // Transform position into clip space using projection and view matrix
    gl_Position = projectionMatrix * skyMatrix * vec4(in_Position, 1.0);
}

#version 150

// Input attributes from vertex data
in vec3 in_Position;      // Vertex position in model space
in vec2 inTexCoord;       // Texture coordinates
in vec3 in_Normal;        // Normal vector in model space

// Transformation matrices
uniform mat4 mdlMatrix;       // Model matrix (object space → world space)
uniform mat4 lookAtMatrix;    // View matrix (world space → view/camera space)
uniform mat4 projMatrix;      // Projection matrix (view space → clip space)
uniform mat4 matrixShadow;    // Light-space transformation for shadow mapping

// Outputs to the fragment shader
out vec2 texCoord;                // Texture coordinates
out vec3 transformedNormal;       // Normal in view space
out vec3 surfacePos;              // Position in view space (used to compute view direction)
out vec3 pos;                     // Original model-space position (used for conditionals)
out vec4 lightView_Position;      // Position in light space for shadow map sampling

void main(void)
{
    // Compute final vertex position in clip space
    gl_Position = projMatrix * lookAtMatrix * mdlMatrix * vec4(in_Position, 1.0);

    // Compute transformed normal for lighting in view space
    mat3 normalMatrix = transpose(inverse(mat3(lookAtMatrix * mdlMatrix)));
    transformedNormal = normalize(normalMatrix * in_Normal);

    // Pass through texture coordinates
    texCoord = inTexCoord;

    // Store original model-space position
    pos = in_Position;

    // Compute position in view space (used for specular lighting)
    surfacePos = vec3(lookAtMatrix * mdlMatrix * vec4(in_Position, 1.0));

    // Compute light-space position for shadow comparison
    lightView_Position = matrixShadow * mdlMatrix * vec4(in_Position, 1.0);
}

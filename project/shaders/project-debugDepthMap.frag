#version 330 core

out vec4 FragColor;       // Final fragment color
in vec2 TexCoords;        // Interpolated texture coordinates

// Depth map and camera parameters
uniform sampler2D depthMap;
uniform float near_plane;
uniform float far_plane;

// Converts non-linear depth (perspective) to linear depth
float LinearizeDepth(float depth)
{
    float z = depth * 2.0 - 1.0; // Convert from [0,1] to NDC [-1,1]
    return (2.0 * near_plane * far_plane) / (far_plane + near_plane - z * (far_plane - near_plane));	
}

void main()
{             
    // Sample raw depth value from shadow map
    float depthValue = texture(depthMap, TexCoords).r;

    // If using a perspective light projection, linearize it and normalize
    // FragColor = vec4(vec3(LinearizeDepth(depthValue) / far_plane), 1.0); 

    // For orthographic projections, raw depth is already linear
    FragColor = vec4(vec3(depthValue), 1.0); 
}

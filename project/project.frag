#version 150

// Final color output
out vec4 FragColor;

// Inputs from the vertex shader
in vec3 transformedNormal;        // Normal in view space
in vec2 texCoord;                 // Texture coordinates
in vec3 surfacePos;               // Position in view space
in vec3 pos;                      // Original model-space position
in vec4 lightView_Position;       // Position in light space

// Uniforms for textures and materials
uniform sampler2D texUnit;        // Diffuse texture
uniform sampler2DShadow shadow;   // Shadow depth map
uniform vec3 color;               // Base color if no texture is used
uniform float texUnitYes;         // Flag to determine if texture should be used

// Lighting parameters
uniform vec3 sunDirection;        // Direction of sunlight in world space
uniform vec3 sunColor;            // Color of the sunlight
uniform float specularExponent;   // Shininess factor for specular reflection
uniform mat4 lookAtMatrix;        // View matrix (used to rotate light vector into view space)

void main(void)
{
    // Transform the sun direction into view space
    vec3 light = normalize(mat3(lookAtMatrix) * sunDirection);

    // Calculate diffuse lighting using Lambert's cosine law
    float diff = max(dot(normalize(transformedNormal), light), 0.0);

    // Calculate specular reflection using Phong model
    vec3 reflectDirection = reflect(-light, transformedNormal);
    vec3 viewDirection = normalize(-surfacePos);
    float spec = pow(max(dot(viewDirection, reflectDirection), 0.0), specularExponent);

    // --- Final lighting calculation depends on y-position ---
    if (pos.y == 0.0)
    {
        // For ground or flat geometry: no specular, only textured diffuse lighting
        FragColor = texture(texUnit, texCoord) * diff;
    }
    else
    {
        // For buildings/objects: use lighting + optional texture or color

        vec4 lighting = vec4(sunColor * (diff + spec) * 0.4, 1.0);

        if (texUnitYes == 1)
        {
            // If texture is enabled, combine texture and lighting
            FragColor = texture(texUnit, texCoord) * 0.6 + lighting * 1.5;
        }
        else
        {
            // If no texture, use color and lighting
            FragColor = vec4(sunColor * (diff + spec) * 0.6 + color * 0.6, 1.0);
        }
    }

    // Shadow mapping: project fragment into light space
    vec3 p = lightView_Position.xyz / lightView_Position.w;

    // If inside shadow map bounds, apply shadow factor
    if (p.x <= 1 && p.y <= 1 && p.x >= 0 && p.y >= 0)
    {
        // Sample shadow map with projection and apply soft shadow clamp
        FragColor *= clamp(textureProj(shadow, lightView_Position), 0.2, 1.0);
    }
}

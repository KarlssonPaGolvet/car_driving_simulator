#version 150

// Vertex attributes and uniforms
in vec3 in_Position;           // Local position of triangle vertex (billboard)
uniform mat4 myMatrix;         // Transformation to particle origin
uniform mat4 projMatrix;       // Projection matrix
uniform mat4 lookAtMatrix;     // View matrix
uniform float time;            // Animation time (per explosion)

// Output to fragment shader
out vec2 texCoord;

// Source: https://computer-graphics.se/demopage/instancing-demos.html
void main(void)
{
    // Compute a unique angle for each instance
    float angle = gl_InstanceID * 0.618f * 6.2831; // 2π * φ

    // Compute a slightly different speed per instance (adds variety)
    float speed = 2.0 + mod(gl_InstanceID, 5) * 0.3;

    // Compute how far from center the particle moves based on time
    float radius = time * speed * 10.0;

    // Compute direction vector in 2D (XY plane)
    vec3 dir = vec3(cos(angle), sin(angle), 0.0);
    vec3 offset = dir * radius;

    // Compute final world position of this vertex in the particle
    // (offset + scaled local triangle shape)
    vec4 worldPos = vec4(offset + in_Position * 0.6, 1.0);

    // Convert local triangle coords to [0,1] tex coords
    texCoord = in_Position.xy + 0.5;

    // Final transformed position in clip space
    gl_Position = projMatrix * lookAtMatrix * myMatrix * worldPos;
}

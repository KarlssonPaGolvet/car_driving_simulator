#version 150

// Vertex attributes and uniforms
in vec3 in_Position;           // Vertex position
uniform mat4 myMatrix;         // Transformation matrix
uniform mat4 projMatrix;       // Projection matrix
uniform mat4 lookAtMatrix;     // View matrix
uniform float time;            // Animation time

// Output to fragment shader
out vec2 texCoord;

// Source: https://computer-graphics.se/demopage/instancing-demos.html
void main(void)
{
    // Compute a unique angle for each instance
    float angle = gl_InstanceID * 0.618f * 6.2831; // 2π * φ

    // Compute a slightly different speed per instance
    float speed = 2.0 + mod(gl_InstanceID, 5) * 0.3;

    // Compute how far from center the particle moves based on time
    float radius = time * speed * 10.0;

    // Compute direction vector in 2D
    vec3 dir = vec3(cos(angle), sin(angle), 0.0);
    vec3 offset = dir * radius;

    // Compute final world position of this vertex in the particle
    vec4 worldPos = vec4(offset + in_Position * 0.6, 1.0);

    // Convert local coords to tex coords
    texCoord = in_Position.xy + 0.5;

    // Final transformed position
    gl_Position = projMatrix * lookAtMatrix * myMatrix * worldPos;
}

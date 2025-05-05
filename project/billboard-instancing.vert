#version 150

in  vec3 in_Position;
uniform mat4 myMatrix;
uniform mat4 projMatrix;
uniform mat4 lookAtMatrix;
uniform float angle;
out vec2 texCoord;
uniform float time;

void main(void)
{
    float angle = gl_InstanceID * 0.618f * 6.2831; // Unique direction
    float speed = 2.0 + mod(gl_InstanceID, 5) * 0.3; // Variation in speed
    float radius = time * speed * 10.0;

    // Particle direction
    vec3 dir = vec3(cos(angle), sin(angle), 0.0);
    vec3 offset = dir * radius;

    // Billboard triangle (in_Position is just local triangle coords)
    vec4 worldPos = vec4(offset + in_Position * 0.6, 1.0); // Keep triangle small
    texCoord = in_Position.xy + 0.5;

    gl_Position = projMatrix * lookAtMatrix * myMatrix * worldPos;
}

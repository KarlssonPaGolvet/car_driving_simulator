#version 150

in vec3 in_Position;
uniform mat4 mvp;
uniform mat4 mdlMatrix;
void main(void)
{
  gl_Position = mvp * mdlMatrix * vec4(in_Position, 1.0);
}

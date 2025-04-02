#version 150

in  vec3 in_Position;
in vec2 inTexCoord;
uniform mat4 mdlMatrix;
uniform mat4 projMatrix;
uniform mat4 lookAtMatrix;
in vec3 in_Normal;
out vec2 texCoord;
uniform sampler2D texUnit;
out vec3 transformedNormal;
uniform vec3 color;
out vec3 surfacePos;

void main(void)
{
	gl_Position = projMatrix*lookAtMatrix*mdlMatrix*vec4(in_Position, 1.0);
	mat3 normalMatrix1 = mat3(transpose(inverse(lookAtMatrix * mdlMatrix)));
	transformedNormal = normalMatrix1 * in_Normal;
	texCoord = inTexCoord;
	surfacePos = vec3(lookAtMatrix * mdlMatrix * vec4(in_Position, 1.0));
}

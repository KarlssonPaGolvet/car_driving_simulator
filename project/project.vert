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
out vec3 pos;
uniform mat4 matrixShadow;
out vec4 lightView_Position;

void main(void)
{
	gl_Position = projMatrix*lookAtMatrix*mdlMatrix*vec4(in_Position, 1.0);
	//mat3 normalMatrix1 = mat3(transpose(inverse(lookAtMatrix * mdlMatrix)));
	//mat3 normalMatrix1 = mat3(projMatrix*lookAtMatrix*mdlMatrix);
	//transformedNormal = normalMatrix1 * in_Normal;
	mat3 normalMatrix = transpose(inverse(mat3(lookAtMatrix * mdlMatrix)));
	transformedNormal = normalize(normalMatrix * in_Normal);
	texCoord = inTexCoord;
	pos = in_Position;

	lightView_Position = matrixShadow * mdlMatrix * vec4(in_Position, 1.0f);

	//surfacePos = vec3(lookAtMatrix * mdlMatrix * vec4(in_Position, 1.0));
}

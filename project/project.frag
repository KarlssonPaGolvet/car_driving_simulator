#version 150

out vec4 out_Color;
out vec4 FragColor;
in vec3 transformedNormal;
in vec2 texCoord;
uniform sampler2D texUnit;
uniform vec3 color;

uniform vec3 lightSourcesDirPosArr[4];
uniform vec3 lightSourcesColorArr[4];
uniform float specularExponent;
uniform bool isDirectional[4];
uniform mat4 lookAtMatrix;

in vec3 surfacePos;
in vec3 pos;

void main(void)
{
	/*vec3 totC = vec3(0.0, 0.0, 0.0);
	vec3 light;

	for (int i = 0; i < 4; i++)
	{
		if (isDirectional[i])
		{
			light = normalize(mat3(lookAtMatrix) * lightSourcesDirPosArr[i]);
		} else 
		{
			light = normalize(vec3(lookAtMatrix * vec4(lightSourcesDirPosArr[i],1)) - surfacePos);
		}
		float diff;
		diff = dot(normalize(transformedNormal), light);
		diff = clamp(diff, 0, 1);

		vec3 reflectDirection = reflect(-light, transformedNormal);
		vec3 viewDirection = normalize(-surfacePos);
		
		float spec = 0.0;
		spec = pow(max(dot(viewDirection, reflectDirection), 0.0), specularExponent);
		

		totC += (lightSourcesColorArr[i] * (diff + spec) * 0.5);
	}
	
	//out_Color = vec4(totC, 1.0); */
	//FragColor = texture(texUnit, texCoord);
	const vec3 light = vec3(0.58, 0.58, -2);

	float shade;
	shade = dot(normalize(transformedNormal), light);
	shade = clamp(shade, 0, 1);
	//out_Color = vec4(color, 1.0) * shade;
	if (pos.y == 0.0)
	{
		FragColor = texture(texUnit, texCoord) * shade;
		//if (pos.x < 100 && pos.z < 100) {
		//	vec3 xcolor = vec3(1.0, 1.0, 0.0);
		//	FragColor = vec4(xcolor, 1.0) * shade;
		//} else {
		//	vec3 xcolor = vec3(0.0, 0.0, 1.0);
		//	FragColor = vec4(xcolor, 1.0) * shade;
		//}
			
		
		//if (int(pos.x) % 40 < 10 || int(pos.z) % 40 < 10)
		//{
		//	out_Color = vec4(0.0, 0.0, 1.0, 1.0) * shade;
		//}
		//else 
		//{
		//	out_Color = vec4(1.0, 1.0, 0.0, 1.0) * shade;
		//}
	}
	else 
	{
		FragColor = vec4(color, 1.0) * shade;
	}

}

#version 150

out vec4 FragColor;
in vec3 transformedNormal;
in vec2 texCoord;
uniform sampler2D texUnit;
uniform vec3 color;

uniform vec3 sunDirection;
uniform vec3 sunColor;
uniform float specularExponent;
uniform mat4 lookAtMatrix;
uniform float texUnitYes;

in vec3 surfacePos;
in vec3 pos;
in vec4 lightView_Position;

uniform sampler2DShadow shadow; // Depth map

void main(void)
{
	
	// world -> view: light in view
	vec3 light = normalize(mat3(lookAtMatrix) * sunDirection);
	float diff;
	diff = dot(normalize(transformedNormal), light);
	diff = clamp(diff, 0, 1);

	
	vec3 reflectDirection = reflect(-light, transformedNormal);
	vec3 viewDirection = normalize(-surfacePos);
	
	float spec = 0.0;
	spec = pow(max(dot(viewDirection, reflectDirection), 0.0), specularExponent);
	
	if (pos.y == 0.0)
	{
		FragColor = texture(texUnit, texCoord) * (diff);
	}
	else {	
		vec4 lighting = vec4(sunColor * (diff + spec) * 0.4, 1.0);
		if (texUnitYes == 1) {
			FragColor = texture(texUnit, texCoord) * 0.6f + vec4(sunColor * (diff + spec)  * 0.6f, 1.0f);
		} 
		else {
			FragColor = vec4(sunColor * (diff + spec) * 0.6f + color * 0.6f, 1.0f);
		}
	}

	vec3 p = lightView_Position.xyz / lightView_Position.w;
	if (p.x <= 1 && p.y <= 1 && p.x >= 0 && p.y >= 0){
		FragColor *= clamp(textureProj( shadow, lightView_Position), 0.2, 1) ;
	}

}

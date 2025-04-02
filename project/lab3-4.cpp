// Lab 1-1.
// This is the same as the first simple example in the course book,
// but with a few error checks.
// Remember to copy your file to a new on appropriate places during the lab so you keep old results.
// Note that the files "lab1-1.frag", "lab1-1.vert" are required.

#include "GL_utilities.h"
#include "MicroGlut.h"
#include <math.h>
#define MAIN
#include "LittleOBJLoader.h"
#include "LoadTGA.h"
#include "VectorUtils4.h"

// uses framework OpenGL
// uses framework Cocoa

#define near 1.0

#define far 500.0

#define right 0.5

#define left -0.5

#define top 0.5

#define bottom -0.5

#define kGroundSize 100.0f

// Ground
vec3 vertices[] =
{
 	vec3(-kGroundSize,0.0f,-kGroundSize),
 	vec3(-kGroundSize,0.0f,kGroundSize),
 	vec3(kGroundSize,-0.0f,-kGroundSize),
 	vec3(kGroundSize,-0.0f,kGroundSize)
};

vec3 vertex_normals[] =
{
  	vec3(0.0f,1.0f,0.0f),
  	vec3(0.0f,1.0f,0.0f),
  	vec3(0.0f,1.0f,0.0f),
  	vec3(0.0f,1.0f,0.0f)
};

vec2 tex_coords[] =
{
  	vec2(0.0f,0.0f),
  	vec2(0.0f,20.0f),
  	vec2(20.0f,0.0f), 
  	vec2(20.0f,20.0f)
};
GLuint indices[] =
{
  0, 1, 2, 1, 3, 2
};
vec3 groundColor = vec3(0.5, 0.2, 0.8);

// Light sources
vec3 lightSourcesColorsArr[] = { 
	vec3(1.0f, 0.0f, 0.0f), // Red light
	vec3(0.0f, 1.0f, 0.0f), // Green light
	vec3(0.0f, 0.0f, 1.0f), // Blue light
	vec3(1.0f, 1.0f, 1.0f)  // White light
};

GLint isDirectional[] = {0,0,1,1};

vec3 lightSourcesDirectionsPositions[] = 
{ 	vec3(10.0f, 5.0f, 0.0f), // Red light, positional
	vec3(0.0f, 5.0f, 10.0f), // Green light, positional
	vec3(-1.0f, 0.0f, 0.0f), // Blue light along X
	vec3(0.0f, 0.0f, -1.0f)  // White light along Z
};

GLfloat specularExponent[] = {100.0, 200.0, 60.0};

// Projection
GLfloat projectionMatrix[] = {
	2.0f*near/(right-left), 0.0f, (right+left)/(right-left), 0.0f,
	0.0f, 2.0f*near/(top-bottom), (top+bottom)/(top-bottom), 0.0f,
	0.0f, 0.0f, -(far + near)/(far - near), -2*far*near/(far - near),
	0.0f, 0.0f, -1.0f, 0.0f 
	};

// View matrix
mat4 lookAtMatrix = lookAt(24.0f, 10.0f, 0.0f, 
						   0.0f, 10.0f, 0.0f,
						   0.0f, 1.0f, 0.0f);

// Globals
Model *blade, *balcony, *roof, *walls; // Windmill
Model *teapot;
Model *ground, *skybox;
mat4 rot, rot2, trans, total;
mat4 skyMatrix;

// Reference to shader program
GLuint program;
GLuint skyProgram;
GLuint myTex;
GLuint skyTex;

// Vertex array object
unsigned int vertexArrayObjID;

void init(void)
{
	glutRepeatingTimer(10);

	// Windmill
	blade = LoadModel("windmill/blade.obj");
	balcony = LoadModel("windmill/windmill-balcony.obj");
	roof = LoadModel("windmill/windmill-roof.obj");
	walls = LoadModel("windmill/windmill-walls2.obj");

	// Teapot
	teapot = LoadModel("models/various/teapot.obj");

	// Environment
	ground = LoadDataToModel(vertices, vertex_normals, tex_coords, &groundColor, indices, 4, 6);

	// Skybox
	//skybox = LoadModel("skybox-alt/skybox-full-tweaked.obj");
	skybox = LoadModel("skybox/skyboxfull.obj");
	
	// Textures
	LoadTGATextureSimple("grass.tga", &myTex); // Not used at the moment
	//LoadTGATextureSimple("skybox-alt/cloud-landscape.tga", &skyTex);
	LoadTGATextureSimple("skybox/SkyBoxFull.tga", &skyTex);

	dumpInfo();

	// GL inits
	glClearColor(0.2,0.2,0.5,0);
	printError("GL inits");

	// Load and compile standard shaders
	program = loadShaders("lab3-4.vert", "lab3-4.frag");
	printError("init shader");
	
	glUniformMatrix4fv(glGetUniformLocation(program, "projectionMatrix"), 1, GL_TRUE, projectionMatrix);
	glUniform1i(glGetUniformLocation(program, "texUnit"), 0); // Texture unit 0

	// Load and compile skybox shaders
	skyProgram = loadShaders("lab3-4-sky.vert", "lab3-4-sky.frag");
  	printError("init shader");

	glUniformMatrix4fv(glGetUniformLocation(skyProgram, "projectionMatrix"), 1, GL_TRUE, projectionMatrix);
  	glUniform1i(glGetUniformLocation(skyProgram, "texUnit"), 0);
	
	glActiveTexture(GL_TEXTURE0);

	printError("init arrays");
}

/*
Function that controls movement in the program
*/
void checkKeys() 
{
	if (glutKeyIsDown('w')) // Moving forwards
	{
		lookAtMatrix = T(0, 0, 0.4) * lookAtMatrix;
	}	
	if (glutKeyIsDown('a')) // Moving left
	{
		lookAtMatrix = T(0.4, 0, 0) * lookAtMatrix;
	}	
	if (glutKeyIsDown('s')) // Moving backwards
	{
		lookAtMatrix = T(0, 0, -0.4) * lookAtMatrix;
	}	
	if (glutKeyIsDown('d')) // Moving right
	{
		lookAtMatrix = T(-0.4, 0, 0) * lookAtMatrix;
	}	
	if (glutKeyIsDown(GLUT_KEY_UP)) // Moving up
	{
		lookAtMatrix = T(0, -0.4, 0) * lookAtMatrix;
	}	
	if (glutKeyIsDown(GLUT_KEY_DOWN)) // Moving down
	{
		lookAtMatrix = T(0, 0.4, 0) * lookAtMatrix;
	}
	if (glutKeyIsDown(GLUT_KEY_LEFT)) // Rotating left
	{
		lookAtMatrix = Ry(-M_PI/200) * lookAtMatrix;
	}
	if (glutKeyIsDown(GLUT_KEY_RIGHT)) // Rotating right
	{
		lookAtMatrix = Ry(M_PI/200) * lookAtMatrix;
	}
	if (glutKeyIsDown('x')) // To be able to rotate around X axis
	{
		lookAtMatrix = Rx(-M_PI/200) * lookAtMatrix;
	}
	if (glutKeyIsDown('z')) // To be able to rotate around Z axis
	{
		lookAtMatrix = Rz(-M_PI/200) * lookAtMatrix;
	}
}

/*
Function that draws the windmill object in the program
*/
void drawWindmill(GLfloat t)
{
	glUniform1f(glGetUniformLocation(program, "specularExponent"), specularExponent[1]);
	/*
	Balcony
	*/
	total = T(0.0, 0.0, 0.0);
	vec3 col = vec3(1.0, 1.0,1.0);
	glUniform3fv(glGetUniformLocation(program, "color"), 1, (GLfloat*)&col);
	glUniformMatrix4fv(glGetUniformLocation(program, "mdlMatrix"), 1, GL_TRUE, total.m);
	DrawModel(balcony, program, "in_Position", "in_Normal", NULL);

	/*
	Roof
	*/
	col = vec3(1.0, 1.0,1.0);
	glUniform3fv(glGetUniformLocation(program, "color"), 1, (GLfloat*)&col);
	glUniformMatrix4fv(glGetUniformLocation(program, "mdlMatrix"), 1, GL_TRUE, total.m);
	DrawModel(roof, program, "in_Position", "in_Normal", NULL);

	/*
	Walls
	*/
	col = vec3(1.0, 1.0,1.0);
	glUniform3fv(glGetUniformLocation(program, "color"), 1, (GLfloat*)&col);
	glUniformMatrix4fv(glGetUniformLocation(program, "mdlMatrix"), 1, GL_TRUE, total.m);
	DrawModel(walls, program, "in_Position", "in_Normal", NULL);

	/*
	Blades
	*/
	col = vec3(1.0, 1.0,1.0);
	glUniform3fv(glGetUniformLocation(program, "color"), 1, (GLfloat*)&col);
	trans = T(4.5, 9.2, 0.0);
	rot = Rx(-t/500);
	total = trans*rot;
	glUniformMatrix4fv(glGetUniformLocation(program, "mdlMatrix"), 1, GL_TRUE, total.m);
	DrawModel(blade, program, "in_Position", "in_Normal", NULL);

	total = trans*rot*Rx(M_PI/2);
	glUniformMatrix4fv(glGetUniformLocation(program, "mdlMatrix"), 1, GL_TRUE, total.m);
	DrawModel(blade, program, "in_Position", "in_Normal", NULL);

	total = trans*rot*Rx(M_PI);
	glUniformMatrix4fv(glGetUniformLocation(program, "mdlMatrix"), 1, GL_TRUE, total.m);
	DrawModel(blade, program, "in_Position", "in_Normal", NULL);

	total = trans*rot*Rx(3*M_PI/2);
	glUniformMatrix4fv(glGetUniformLocation(program, "mdlMatrix"), 1, GL_TRUE, total.m);
	DrawModel(blade, program, "in_Position", "in_Normal", NULL);
}

/*
Function that draws the teapot
*/
void drawTeapot()
{
	glUniform1f(glGetUniformLocation(program, "specularExponent"), specularExponent[2]);

	total = T(20.0, 0.0, 20.0);
	vec3 col = vec3(1.0, 1.0,1.0);
	glUniform3fv(glGetUniformLocation(program, "color"), 1, (GLfloat*)&col);
	glUniformMatrix4fv(glGetUniformLocation(program, "mdlMatrix"), 1, GL_TRUE, total.m);
	DrawModel(teapot, program, "in_Position", "in_Normal", NULL);
}

/*
Function that draws the environment
*/
void drawEnvironment()
{
	glUniform1f(glGetUniformLocation(program, "specularExponent"), specularExponent[0]);
	/*
	Ground
	*/
	vec3 col = vec3(0.0, 0.0, 0.0);
	glUniform3fv(glGetUniformLocation(program, "color"), 1, (GLfloat*)&col);
	total = T(0.0, 0.0, 0.0);
	glUniformMatrix4fv(glGetUniformLocation(program, "mdlMatrix"), 1, GL_TRUE, total.m);
	DrawModel(ground, program, "in_Position", "in_Normal", NULL);
}

/*
Function that draws the background, a.k.a. the skybox
*/
void drawSkyBox()
{
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);

	skyMatrix = lookAtMatrix;
	skyMatrix.m[3] = 0;
  	skyMatrix.m[7] = 0;
  	skyMatrix.m[11] = 0;
	
  	glUniformMatrix4fv(glGetUniformLocation(skyProgram, "skyMatrix"), 1, GL_TRUE, skyMatrix.m);
	glActiveTexture(GL_TEXTURE0);
  	glBindTexture(GL_TEXTURE_2D, skyTex);
  	DrawModel(skybox, skyProgram, "in_Position", NULL, "inTexCoord");

	glEnable(GL_DEPTH_TEST);
}

void display(void)
{
	printError("pre display");
	GLfloat t = (GLfloat)glutGet(GLUT_ELAPSED_TIME);
	// clear the screen
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	checkKeys();

	glUseProgram(skyProgram);
	drawSkyBox();

	glUseProgram(program);
	glBindTexture(GL_TEXTURE_2D, myTex);

	glUniform3fv(glGetUniformLocation(program, "lightSourcesDirPosArr"), 4, &lightSourcesDirectionsPositions[0].x);
	glUniform3fv(glGetUniformLocation(program, "lightSourcesColorArr"), 4, &lightSourcesColorsArr[0].x);
	glUniform1iv(glGetUniformLocation(program, "isDirectional"), 4, isDirectional);
	glUniformMatrix4fv(glGetUniformLocation(program, "projMatrix"), 1, GL_TRUE, projectionMatrix);
	glUniformMatrix4fv(glGetUniformLocation(program, "lookAtMatrix"), 1, GL_TRUE, lookAtMatrix.m);

	drawWindmill(t);
	drawTeapot();
	drawEnvironment();

	printError("display");
	
	glutSwapBuffers();
}


int main(int argc, char *argv[])
{
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
	glutInit(&argc, argv);
	glutInitContextVersion(3, 2);
	glutInitWindowSize(600, 600);
	glutCreateWindow ("Lab 3");
	glutDisplayFunc(display); 
	init ();
	glutMainLoop();
	return 0;
}

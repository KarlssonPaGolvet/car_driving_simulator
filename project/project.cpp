// Lab 1-1.
// This is the same as the first simple example in the course book,
// but with a few error checks.
// Remember to copy your file to a new on appropriate places during the lab so you keep old results.
// Note that the files "lab1-1.frag", "lab1-1.vert" are required.

#include "GL_utilities.h"
#include "MicroGlut.h"
#include <math.h>
#include <chrono>
#include <format>
#define MAIN
#include "LittleOBJLoader.h"
#include "LoadTGA.h"
#include "VectorUtils4.h"
#include "Car.h"
#include "Map.h"
#include "LoadTexture-with-demo/LoadTexture.h"
#include "my-stbtt/my-stbtt-lib.h"
#include "CollisionHandler.h"

// uses framework OpenGL
// uses framework Cocoa

#define near 1.0

#define far 500.0

#define right 0.5

#define left -0.5

#define top 0.5

#define bottom -0.5

#define kGroundSize 120.0f


const int mapWidth = 20;
const int mapHeight = 20;
GLuint mapTexID1;
GLuint mapTexID2;
GLuint mapTexID3;
GLuint mapTexID4;
GLuint mapTexID5;
GLuint mapTexID6;
GLuint mapTexID7, mapTexID8, mapTexID9, mapTexID10, mapTexID11, mapTexID12;
unsigned char mapData1[mapWidth * mapHeight * 3]; // RGB
unsigned char mapData2[mapWidth * mapHeight * 3]; // RGB
unsigned char mapData3[mapWidth * mapHeight * 3]; // RGB
unsigned char mapData4[mapWidth * mapHeight * 3]; // RGB
unsigned char mapData5[mapWidth * mapHeight * 3]; // RGB
unsigned char mapData6[mapWidth * mapHeight * 3]; // RGB
unsigned char mapData7[mapWidth * mapHeight * 3]; // RGB
unsigned char mapData8[mapWidth * mapHeight * 3]; // RGB
unsigned char mapData9[mapWidth * mapHeight * 3]; // RGB
unsigned char mapData10[mapWidth * mapHeight * 3]; // RGB
unsigned char mapData11[mapWidth * mapHeight * 3]; // RGB
unsigned char mapData12[mapWidth * mapHeight * 3]; // RGB

CollisionHandler collisionHandler;
void gameUpdate(std::chrono::milliseconds deltaTime);

// Ground
vec3 vertices[] =
{
 	vec3(-kGroundSize,0.0f,-kGroundSize),
 	vec3(-kGroundSize,0.0f,kGroundSize),
 	vec3(kGroundSize,-0.0f,-kGroundSize),
 	vec3(kGroundSize,-0.0f,kGroundSize)
};

//Tile
vec3 vertices2[] =
{
 	vec3(-6.0f,0.0f,-6.0f),
 	vec3(-6.0f,0.0f,6.0f),
 	vec3(6.0f,-0.0f,-6.0f),
 	vec3(6.0f,-0.0f,6.0f)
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

vec2 tex_coords1[] =
{
  	vec2(0.0f,0.0f),
  	vec2(0.0f,1.0f),
  	vec2(1.0f,0.0f), 
  	vec2(1.0f,1.0f)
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
Model *blade, *balcony, *roof, *walls, *environment; // Windmill
Car car;
Map map;
//Model *car;
Model *ground, *tile, *skybox, *house, *watch_tower, *oldHouse;
mat4 rot, rot2, trans, total;
mat4 skyMatrix;

// Reference to shader program
GLuint program;
GLuint skyProgram;
GLuint myTex;
GLuint skyTex, houseTex, watchTex, oldHouseTex;


void createRoad1() {
	for (int x = 0; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData1[index + 0] = 128; // R
			mapData1[index + 1] = 128; // G
			mapData1[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	glGenTextures(1, &mapTexID1);
	glBindTexture(GL_TEXTURE_2D, mapTexID1);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, mapWidth, mapHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData1);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void createRoad2() {
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 19; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData2[index + 0] = 128; // R
			mapData2[index + 1] = 128; // G
			mapData2[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	glGenTextures(1, &mapTexID2);
	glBindTexture(GL_TEXTURE_2D, mapTexID2);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, mapWidth, mapHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData2);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void createRoad3() {
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 19; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData3[index + 0] = 128; // R
			mapData3[index + 1] = 128; // G
			mapData3[index + 2] = 128; // B
		}
	}
	for (int x = 0; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData3[index + 0] = 128; // R
			mapData3[index + 1] = 128; // G
			mapData3[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	glGenTextures(1, &mapTexID3);
	glBindTexture(GL_TEXTURE_2D, mapTexID3);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, mapWidth, mapHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData3);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void createRoad4() {
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 15; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData4[index + 0] = 128; // R
			mapData4[index + 1] = 128; // G
			mapData4[index + 2] = 128; // B
		}
	}
	for (int x = 0; x <= 15; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData4[index + 0] = 128; // R
			mapData4[index + 1] = 128; // G
			mapData4[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	glGenTextures(1, &mapTexID4);
	glBindTexture(GL_TEXTURE_2D, mapTexID4);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, mapWidth, mapHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData4);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void createRoad5() {
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 15; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData5[index + 0] = 128; // R
			mapData5[index + 1] = 128; // G
			mapData5[index + 2] = 128; // B
		}
	}
	for (int x = 4; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData5[index + 0] = 128; // R
			mapData5[index + 1] = 128; // G
			mapData5[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	glGenTextures(1, &mapTexID5);
	glBindTexture(GL_TEXTURE_2D, mapTexID5);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, mapWidth, mapHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData5);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void createRoad6() {
	for (int x = 4; x <= 15; ++x) {
		for (int y = 4; y <= 19; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData6[index + 0] = 128; // R
			mapData6[index + 1] = 128; // G
			mapData6[index + 2] = 128; // B
		}
	}
	for (int x = 0; x <= 15; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData6[index + 0] = 128; // R
			mapData6[index + 1] = 128; // G
			mapData6[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	glGenTextures(1, &mapTexID6);
	glBindTexture(GL_TEXTURE_2D, mapTexID6);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, mapWidth, mapHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData6);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void createRoad7() {
	for (int x = 4; x <= 15; ++x) {
		for (int y = 4; y <= 19; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData7[index + 0] = 128; // R
			mapData7[index + 1] = 128; // G
			mapData7[index + 2] = 128; // B
		}
	}
	for (int x = 4; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData7[index + 0] = 128; // R
			mapData7[index + 1] = 128; // G
			mapData7[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	glGenTextures(1, &mapTexID7);
	glBindTexture(GL_TEXTURE_2D, mapTexID7);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, mapWidth, mapHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData7);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void createRoad8() {
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 19; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData9[index + 0] = 128; // R
			mapData9[index + 1] = 128; // G
			mapData9[index + 2] = 128; // B
		}
	}
	for (int x = 4; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData9[index + 0] = 128; // R
			mapData9[index + 1] = 128; // G
			mapData9[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	glGenTextures(1, &mapTexID9);
	glBindTexture(GL_TEXTURE_2D, mapTexID9);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, mapWidth, mapHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData9);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void createRoad9() {
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 19; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData10[index + 0] = 128; // R
			mapData10[index + 1] = 128; // G
			mapData10[index + 2] = 128; // B
		}
	}
	for (int x = 0; x <= 15; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData10[index + 0] = 128; // R
			mapData10[index + 1] = 128; // G
			mapData10[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	glGenTextures(1, &mapTexID10);
	glBindTexture(GL_TEXTURE_2D, mapTexID10);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, mapWidth, mapHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData10);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void createRoad10() {
	for (int x = 0; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData11[index + 0] = 128; // R
			mapData11[index + 1] = 128; // G
			mapData11[index + 2] = 128; // B
		}
	}
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 15; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData11[index + 0] = 128; // R
			mapData11[index + 1] = 128; // G
			mapData11[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	glGenTextures(1, &mapTexID11);
	glBindTexture(GL_TEXTURE_2D, mapTexID11);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, mapWidth, mapHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData11);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void createRoad11() {
	for (int x = 0; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData12[index + 0] = 128; // R
			mapData12[index + 1] = 128; // G
			mapData12[index + 2] = 128; // B
		}
	}
	for (int x = 4; x <= 15; ++x) {
		for (int y = 4; y <= 19; ++y) {
			int index = (y * mapWidth + x) * 3;
			mapData12[index + 0] = 128; // R
			mapData12[index + 1] = 128; // G
			mapData12[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	glGenTextures(1, &mapTexID12);
	glBindTexture(GL_TEXTURE_2D, mapTexID12);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, mapWidth, mapHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData12);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void createGrass() {
	// Create and upload map texture
	glGenTextures(1, &mapTexID8);
	glBindTexture(GL_TEXTURE_2D, mapTexID8);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, mapWidth, mapHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData8);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void drawHouse(float x, float y)
{
	glUniform1f(glGetUniformLocation(program, "texUnitYes"), 1);
	glBindTexture(GL_TEXTURE_2D, houseTex);
	total = T(x * 12.0, 0.0, y * 12.0) * S(0.75, 0.75, 0.75);
	vec3 col = vec3(1.0, 1.0,1.0);
	glUniform3fv(glGetUniformLocation(program, "color"), 1, (GLfloat*)&col);
	glUniformMatrix4fv(glGetUniformLocation(program, "mdlMatrix"), 1, GL_TRUE, total.m);
	DrawModel(house, program, "in_Position", "in_Normal", "inTexCoord");
}

void drawHouse2(float x, float y)
{
	glUniform1f(glGetUniformLocation(program, "texUnitYes"), 1);
	glBindTexture(GL_TEXTURE_2D, watchTex);
	total = T(x * 12.0, -1.0, y * 12.0) * S(1.5, 1.5, 1.5);
	vec3 col = vec3(1.0, 1.0,1.0);
	glUniform3fv(glGetUniformLocation(program, "color"), 1, (GLfloat*)&col);
	glUniformMatrix4fv(glGetUniformLocation(program, "mdlMatrix"), 1, GL_TRUE, total.m);
	DrawModel(watch_tower, program, "in_Position", "in_Normal", "inTexCoord");
}

void drawHouse3(float x, float y)
{
	glUniform1f(glGetUniformLocation(program, "texUnitYes"), 1);
	glBindTexture(GL_TEXTURE_2D, oldHouseTex);
	total = T(x * 12.0, 0.0, y * 12.0) * S(0.03, 0.03, 0.03);
	vec3 col = vec3(1.0, 1.0,1.0);
	glUniform3fv(glGetUniformLocation(program, "color"), 1, (GLfloat*)&col);
	glUniformMatrix4fv(glGetUniformLocation(program, "mdlMatrix"), 1, GL_TRUE, total.m);
	DrawModel(oldHouse, program, "in_Position", "in_Normal", "inTexCoord");
}

/*
Function that draws the environment
*/
void drawEnvironment()
{
	for (int x = 0; x < map.GetWidth(); ++x) {
        for (int y = 0; y < map.GetHeight(); ++y) {
			
            // Select the texture based on tile type
            //GLuint currentTexture = mapTexID1;  // Default to grass (mapTexID1)
            if (map.GetNode(x, y) == ROAD_EAST_WEST) {
                glBindTexture(GL_TEXTURE_2D, mapTexID2); // Road texture 1 (straight road)
            } else if (map.GetNode(x, y) == ROAD_CROSS) {
                glBindTexture(GL_TEXTURE_2D, mapTexID3);// Road texture 2 (turn road)
            } else if (map.GetNode(x, y) == ROAD_NORTH_EAST) {
                glBindTexture(GL_TEXTURE_2D, mapTexID4);// Road texture 2 (turn road)
            } else if (map.GetNode(x, y) == ROAD_SOUTH_EAST) {
                glBindTexture(GL_TEXTURE_2D, mapTexID5);// Road texture 2 (turn road)
            } else if (map.GetNode(x, y) == ROAD_NORTH_WEST) {
                glBindTexture(GL_TEXTURE_2D, mapTexID6);// Road texture 2 (turn road)
            } else if (map.GetNode(x, y) == ROAD_SOUTH_WEST) {
                glBindTexture(GL_TEXTURE_2D, mapTexID7);// Road texture 2 (turn road)
            } else if (map.GetNode(x, y) == GRASS) {
                glBindTexture(GL_TEXTURE_2D, mapTexID8);// Road texture 2 (turn road)
            } else if (map.GetNode(x, y) == WEST_EAST_SOUTH) {
                glBindTexture(GL_TEXTURE_2D, mapTexID9);// Road texture 2 (turn road)
            } else if (map.GetNode(x, y) == WEST_EAST_NORTH) {
                glBindTexture(GL_TEXTURE_2D, mapTexID10);// Road texture 2 (turn road)
            } else if (map.GetNode(x, y) == NORTH_SOUTH_WEST) {
                glBindTexture(GL_TEXTURE_2D, mapTexID11);// Road texture 2 (turn road)
            } else if (map.GetNode(x, y) == NORTH_SOUTH_EAST) {
                glBindTexture(GL_TEXTURE_2D, mapTexID12);// Road texture 2 (turn road)
            } else if (map.GetNode(x, y) == BUILDING_1) {
                glBindTexture(GL_TEXTURE_2D, mapTexID8);// Road texture 2 (turn road)
            } else if (map.GetNode(x, y) == BUILDING_2) {
                glBindTexture(GL_TEXTURE_2D, mapTexID8);// Road texture 2 (turn road)
            } else if (map.GetNode(x, y) == BUILDING_3) {
                glBindTexture(GL_TEXTURE_2D, mapTexID8);// Road texture 2 (turn road)
            } else {
				glBindTexture(GL_TEXTURE_2D, mapTexID1);
			}
            
            // Bind the correct texture

            // Set the model matrix for the current tile
			total = T(x * 12.0f, 0.0f, y * 12.0f); // Tile position (adjust the scale as necessary)
            glUniformMatrix4fv(glGetUniformLocation(program, "mdlMatrix"), 1, GL_TRUE, total.m);

            // Draw the current tile
			glUniform1f(glGetUniformLocation(program, "texUnitYes"), 0);
            DrawModel(tile, program, "in_Position", "in_Normal", "inTexCoord");
			if (map.GetNode(x, y) == BUILDING_1) {
				drawHouse(x, y);
			} else if (map.GetNode(x, y) == BUILDING_2) {
				drawHouse2(x, y);
			} else if (map.GetNode(x, y) == BUILDING_3) {
				drawHouse3(x, y);
			}
        }
    }
}

void createCollision(){
	collisionHandler.AddBorder(-4, -4, 232, 232);
	for (int x = 0; x < map.GetWidth(); ++x) {
        for (int y = 0; y < map.GetHeight(); ++y) {
			if (map.GetNode(x, y) == BUILDING_1){
				float const upper_left_x = x * 12 - 5.5;
				float const upper_left_y = y * 12 + 5.5;
				float const lower_right_x = x * 12 + 5.5;
				float const lower_right_y = y * 12 - 6;
				collisionHandler.AddCollisionRectangle(upper_left_x, upper_left_y, lower_right_x, lower_right_y);
			} else if (map.GetNode(x, y) == BUILDING_2){
				float const upper_left_x = x * 12 - 4;
				float const upper_left_y = y * 12 + 4;
				float const lower_right_x = x * 12 + 4;
				float const lower_right_y = y * 12 - 4;
				collisionHandler.AddCollisionRectangle(upper_left_x, upper_left_y, lower_right_x, lower_right_y);
			} else if (map.GetNode(x, y) == BUILDING_3){
				float const upper_left_x = x * 12 - 5;
				float const upper_left_y = y * 12 + 5.5;
				float const lower_right_x = x * 12 + 6.5;
				float const lower_right_y = y * 12 - 4;
				collisionHandler.AddCollisionRectangle(upper_left_x, upper_left_y, lower_right_x, lower_right_y);
			}

		}
    }

}

stbfont *debugFont, *timerFont;

void init(void)
{
	my_stbtt_init();
	debugFont = my_stbtt_initfont("../common/my-stbtt/pdfonts/qumpellkano12.ttf", 50.0);
	timerFont = my_stbtt_initfont("../common/my-stbtt/pdfonts/halt.ttf", 50.0);
	my_stbtt_set_color(1, 0, 0);
	
	
	glutRepeatingTimer(2);
	

	map.LoadMapFromFile("map1.map");

	createCollision();

	// Windmill
	blade = LoadModel("windmill/blade.obj");
	balcony = LoadModel("windmill/windmill-balcony.obj");
	roof = LoadModel("windmill/windmill-roof.obj");
	walls = LoadModel("windmill/windmill-walls2.obj");

	// Car
	car.SetModel(LoadModel("car/Car-Model/Car.obj"));

	// Environment
	ground = LoadDataToModel(vertices, vertex_normals, tex_coords, &groundColor, indices, 4, 6);
	tile = LoadDataToModel(vertices2, vertex_normals, tex_coords1, &groundColor, indices, 4, 6);

	// House
	house = LoadModel("cottage/Cottage_FREE.obj");
	watch_tower = LoadModel("watch-tower/Wooden-Watch-Tower/wooden_watch_tower.obj");
	oldHouse = LoadModel("Old_House/Old_House_Files/Old_House.obj");

	// Skybox
	//skybox = LoadModel("skybox-alt/skybox-full-tweaked.obj");
	skybox = LoadModel("skybox/skyboxfull.obj");
	
	// Textures
	// LoadTGATextureSimple("grass.tga", &myTex); // Not used at the moment
	// LoadTGATextureSimple("skybox-alt/cloud-landscape.tga", &skyTex);
	LoadTGATextureSimple("skybox/SkyBoxFull.tga", &skyTex);
	LoadTGATextureSimple("watch-tower/Wooden-Watch-Tower/textures/Wood_Tower_Col.tga", &watchTex);
	LoadTGATextureSimple("cottage/Cottage_Dirt_Base_Color.tga", &houseTex);
	LoadTGATextureSimple("Old_House/Old_House_Texture/House_body.tga", &oldHouseTex);
	//houseTex = LoadTexture("cottage/Cottage_Clean/Cottage_Clean_Normal.png", 1);

	dumpInfo();

	// GL inits
	glClearColor(0.2,0.2,0.5,0);
	printError("GL inits");

	// Load and compile standard shaders
	program = loadShaders("project.vert", "project.frag");
	printError("init shader");
	
	glUniformMatrix4fv(glGetUniformLocation(program, "projectionMatrix"), 1, GL_TRUE, projectionMatrix);
	glUniform1i(glGetUniformLocation(program, "texUnit"), 0); // Texture unit 0

	// Load and compile skybox shaders
	skyProgram = loadShaders("project-sky.vert", "project-sky.frag");
  	printError("init shader");

	glUniformMatrix4fv(glGetUniformLocation(skyProgram, "projectionMatrix"), 1, GL_TRUE, projectionMatrix);
  	glUniform1i(glGetUniformLocation(skyProgram, "texUnit"), 0);
	
	glActiveTexture(GL_TEXTURE0);

	// Initialize all pixels to grass green
	for (int i = 0; i < mapWidth * mapHeight; ++i) {
		mapData1[i * 3 + 0] = 0;   // R
		mapData1[i * 3 + 1] = 200; // G
		mapData1[i * 3 + 2] = 0;   // B
	}
	for (int i = 0; i < mapWidth * mapHeight; ++i) {
		mapData2[i * 3 + 0] = 0;   // R
		mapData2[i * 3 + 1] = 200; // G
		mapData2[i * 3 + 2] = 0;   // B
	}
	for (int i = 0; i < mapWidth * mapHeight; ++i) {
		mapData3[i * 3 + 0] = 0;   // R
		mapData3[i * 3 + 1] = 200; // G
		mapData3[i * 3 + 2] = 0;   // B
	}
	for (int i = 0; i < mapWidth * mapHeight; ++i) {
		mapData4[i * 3 + 0] = 0;   // R
		mapData4[i * 3 + 1] = 200; // G
		mapData4[i * 3 + 2] = 0;   // B
	}
	for (int i = 0; i < mapWidth * mapHeight; ++i) {
		mapData5[i * 3 + 0] = 0;   // R
		mapData5[i * 3 + 1] = 200; // G
		mapData5[i * 3 + 2] = 0;   // B
	}
	for (int i = 0; i < mapWidth * mapHeight; ++i) {
		mapData6[i * 3 + 0] = 0;   // R
		mapData6[i * 3 + 1] = 200; // G
		mapData6[i * 3 + 2] = 0;   // B
	}
	for (int i = 0; i < mapWidth * mapHeight; ++i) {
		mapData7[i * 3 + 0] = 0;   // R
		mapData7[i * 3 + 1] = 200; // G
		mapData7[i * 3 + 2] = 0;   // B
	}
	for (int i = 0; i < mapWidth * mapHeight; ++i) {
		mapData8[i * 3 + 0] = 0;   // R
		mapData8[i * 3 + 1] = 200; // G
		mapData8[i * 3 + 2] = 0;   // B
	}
	for (int i = 0; i < mapWidth * mapHeight; ++i) {
		mapData9[i * 3 + 0] = 0;   // R
		mapData9[i * 3 + 1] = 200; // G
		mapData9[i * 3 + 2] = 0;   // B
	}
	for (int i = 0; i < mapWidth * mapHeight; ++i) {
		mapData10[i * 3 + 0] = 0;   // R
		mapData10[i * 3 + 1] = 200; // G
		mapData10[i * 3 + 2] = 0;   // B
	}
	for (int i = 0; i < mapWidth * mapHeight; ++i) {
		mapData11[i * 3 + 0] = 0;   // R
		mapData11[i * 3 + 1] = 200; // G
		mapData11[i * 3 + 2] = 0;   // B
	}
	for (int i = 0; i < mapWidth * mapHeight; ++i) {
		mapData12[i * 3 + 0] = 0;   // R
		mapData12[i * 3 + 1] = 200; // G
		mapData12[i * 3 + 2] = 0;   // B
	}

	//assignRoadTypes();
	createRoad1();
	createRoad2();
	createRoad3();
	createRoad4();
	createRoad5();
	createRoad6();
	createRoad7();
	createRoad8();
	createRoad9();
	createRoad10();
	createRoad11();
	createGrass();

	printError("init arrays");
}

bool debugMode{false};
bool gameRunning{true};
std::chrono::time_point start_time = std::chrono::high_resolution_clock::now();
std::chrono::milliseconds inGameTimeSinceStart_ms = static_cast<std::chrono::milliseconds>(0);

void toggleDebugMode(){
	debugMode = !debugMode;
	if (debugMode)
		gameRunning = false;
}

bool debugWasPressedLastFrame{false};
bool pauseWasPressedLastFrame{false};
/*
Function that controls movement in the program
*/
void checkKeys(std::chrono::milliseconds deltaTime) 
{
	if (glutKeyIsDown('.')){
		if (!debugWasPressedLastFrame)
		{
			toggleDebugMode();
		}
		debugWasPressedLastFrame = true;
	}
	else
	{
		debugWasPressedLastFrame = false;
	}

	if (glutKeyIsDown('p'))
	{
		if (!pauseWasPressedLastFrame)
		{
			gameRunning = !gameRunning;
		}
		pauseWasPressedLastFrame = true;
	}else{
		pauseWasPressedLastFrame = false;	
	}

	if(debugMode){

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
		if (glutKeyIsDown('n')){
			gameUpdate(deltaTime);
		}
	} else {
		
		if (glutKeyIsDown('a')) // Moving left
		{
			car.Turn(deltaTime);
			//lookAtMatrix = T(0.4, 0, 0) * lookAtMatrix;
		}	
		if (glutKeyIsDown('d')) // Moving right
		{
			car.Turn(-deltaTime);
			//lookAtMatrix = T(-0.4, 0, 0) * lookAtMatrix;
		}	

		vec3 offset = vec3(40.0f, 25.0f, 0.0f);
		vec3 cameraPosition = car.GetPosition() + offset;
		vec3 up = vec3(0.0f, 1.0f, 0.0f);
		lookAtMatrix = lookAt(cameraPosition, car.GetPosition(), up);
	}
}

/*
Function that draws the car
*/
void drawCar()
{
	glUniform1f(glGetUniformLocation(program, "specularExponent"), specularExponent[2]);
	if (collisionHandler.Collides(car.GetFront().x, car.GetFront().z)) {
		//total = T(60.0, 0.0, 60.0);
		car.SetPosition(120.0, 0.0, 120.0);
		gameRunning = false;
	} 
	total = T(car.GetPosition().x, car.GetPosition().y, car.GetPosition().z) * Ry(car.GetRotation());

	vec3 col = vec3(1.0, 0.0,0.0);
	glUniform3fv(glGetUniformLocation(program, "color"), 1, (GLfloat*)&col);
	glUniformMatrix4fv(glGetUniformLocation(program, "mdlMatrix"), 1, GL_TRUE, total.m);
	glUniform1f(glGetUniformLocation(program, "texUnitYes"), 0);
	DrawModel(car.GetModel(), program, "in_Position", "in_Normal", NULL);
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

/*
Function that is run once every frame
*/
void gameUpdate(std::chrono::milliseconds deltaTime){
	inGameTimeSinceStart_ms += deltaTime;
	car.MoveForward(deltaTime);	
}

std::string formatTime(int64_t milliseconds){
	const int milli = milliseconds % 1000;
	const int sec = (milliseconds / 1000) % 60;
	const int minutes = (milliseconds / 1000 / 60) % 60;
	const int hours = milliseconds / 1000 / 60 / 60;
	
	// Would require c++20
	return std::format("{:02d}:{:02d}:{:02d}:{:03d}", hours, minutes, sec, milli);
	
}

void drawTimer(){
	my_stbtt_set_color(1, 0, 1);
	my_stbtt_print(200, 50, formatTime(inGameTimeSinceStart_ms.count()).c_str(), timerFont);
}


void displayDebugInfo(){
	size_t const collisionObjects = collisionHandler.GetCollisionObjectCount();


	my_stbtt_set_color(1, 0, 0);
	my_stbtt_print(10, 200, "DEBUG", debugFont);
	my_stbtt_print(10, 250, "Player Car:", debugFont);
	float continuationPoint = my_stbtt_print(10, 300, "-x=", debugFont);
	my_stbtt_print(continuationPoint, 300, std::to_string(car.GetPosition().x).c_str(), debugFont);
	continuationPoint = my_stbtt_print(10, 350, "-y=", debugFont);
	my_stbtt_print(continuationPoint, 350, std::to_string(car.GetPosition().y).c_str(), debugFont);
	continuationPoint = my_stbtt_print(10, 400, "-z=", debugFont);
	my_stbtt_print(continuationPoint, 400, std::to_string(car.GetPosition().z).c_str(), debugFont);
	continuationPoint = my_stbtt_print(10, 450, "-frontx=", debugFont);
	my_stbtt_print(continuationPoint, 450, std::to_string(car.GetFront().x).c_str(), debugFont);
	continuationPoint = my_stbtt_print(10, 500, "-fronty=", debugFont);
	my_stbtt_print(continuationPoint, 500, std::to_string(car.GetFront().y).c_str(), debugFont);
	continuationPoint = my_stbtt_print(10, 550, "-frontz=", debugFont);
	my_stbtt_print(continuationPoint, 550, std::to_string(car.GetFront().z).c_str(), debugFont);
	continuationPoint = my_stbtt_print(10, 600, "Collision Objects: ", debugFont);
	my_stbtt_print(continuationPoint, 600, std::to_string(collisionObjects).c_str(), debugFont);
}

std::chrono::time_point lastFrameStart = std::chrono::high_resolution_clock::now();

void display(void)
{
	const std::chrono::milliseconds timeSinceStartOfLastFrame = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - lastFrameStart);
	lastFrameStart = std::chrono::high_resolution_clock::now();
	if (gameRunning){
		gameUpdate(timeSinceStartOfLastFrame);
	} 
	
	printError("pre display");
	GLfloat t = (GLfloat)glutGet(GLUT_ELAPSED_TIME);
	// clear the screen
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	checkKeys(timeSinceStartOfLastFrame);

	//glBindTexture(GL_TEXTURE_2D, mapTexID1);
	//glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, mapWidth, mapHeight, GL_RGB, GL_UNSIGNED_BYTE, mapData);

	glUseProgram(skyProgram);
	drawSkyBox();

	glUseProgram(program);
	glBindTexture(GL_TEXTURE_2D, myTex);

	glUniform3fv(glGetUniformLocation(program, "lightSourcesDirPosArr"), 4, &lightSourcesDirectionsPositions[0].x);
	glUniform3fv(glGetUniformLocation(program, "lightSourcesColorArr"), 4, &lightSourcesColorsArr[0].x);
	glUniform1iv(glGetUniformLocation(program, "isDirectional"), 4, isDirectional);
	glUniformMatrix4fv(glGetUniformLocation(program, "projMatrix"), 1, GL_TRUE, projectionMatrix);
	glUniformMatrix4fv(glGetUniformLocation(program, "lookAtMatrix"), 1, GL_TRUE, lookAtMatrix.m);

	drawEnvironment();
	drawCar();
	drawTimer();

	printError("display");

	if (debugMode) {
		displayDebugInfo();
	}

	glutSwapBuffers();
}


int main(int argc, char *argv[])
{
	// Map map;
	// map.LoadMapFromFile("map1.map");
	// printf("map height: %d\nmap width: %d", map.GetHeight(), map.GetWidth());
	// for (size_t i = 0; i < map.GetHeight() * map.GetWidth(); i++)
	// {
	// 	printf("%d ", map.GetGrid()[i]);
	// }
	

	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
	glutInit(&argc, argv);
	glutInitContextVersion(3, 2);
	glutInitWindowSize(600, 600);
	glutCreateWindow ("Project");
	glutDisplayFunc(display); 
	init ();
	glutMainLoop();
	return 0;
}

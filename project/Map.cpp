#include "Map.h"

void Map::CreateNodes(){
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
	createBuilding1();
	createBuilding2();
	createBuilding3();
	createBuilding4();
}

void Map::createRoad1() {
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // R
		mapData[i * 3 + 1] = 200; // G
		mapData[i * 3 + 2] = 0;   // B
	}
	for (int x = 0; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);
	glBindTexture(GL_TEXTURE_2D, mapTexID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	NodeTypeToTextureIndex.emplace(ROAD_NORTH_SOUTH, mapTexID);
}

void Map::createRoad2() {
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // R
		mapData[i * 3 + 1] = 200; // G
		mapData[i * 3 + 2] = 0;   // B
	}
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 19; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);
	glBindTexture(GL_TEXTURE_2D, mapTexID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	NodeTypeToTextureIndex.emplace(ROAD_EAST_WEST, mapTexID);
}

void Map::createRoad3() {
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // R
		mapData[i * 3 + 1] = 200; // G
		mapData[i * 3 + 2] = 0;   // B
	}
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 19; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	for (int x = 0; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);
	glBindTexture(GL_TEXTURE_2D, mapTexID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	NodeTypeToTextureIndex.emplace(ROAD_CROSS, mapTexID);
}

void Map::createRoad4() {
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // R
		mapData[i * 3 + 1] = 200; // G
		mapData[i * 3 + 2] = 0;   // B
	}
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	for (int x = 0; x <= 15; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);
	glBindTexture(GL_TEXTURE_2D, mapTexID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	NodeTypeToTextureIndex.emplace(ROAD_NORTH_EAST, mapTexID);
}

void Map::createRoad5() {
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // R
		mapData[i * 3 + 1] = 200; // G
		mapData[i * 3 + 2] = 0;   // B
	}
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	for (int x = 4; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);
	glBindTexture(GL_TEXTURE_2D, mapTexID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	NodeTypeToTextureIndex.emplace(ROAD_SOUTH_EAST, mapTexID);
}

void Map::createRoad6() {
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // R
		mapData[i * 3 + 1] = 200; // G
		mapData[i * 3 + 2] = 0;   // B
	}
	for (int x = 4; x <= 15; ++x) {
		for (int y = 4; y <= 19; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	for (int x = 0; x <= 15; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);
	glBindTexture(GL_TEXTURE_2D, mapTexID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	NodeTypeToTextureIndex.emplace(ROAD_NORTH_WEST, mapTexID);
}

void Map::createRoad7() {
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // R
		mapData[i * 3 + 1] = 200; // G
		mapData[i * 3 + 2] = 0;   // B
	}
	for (int x = 4; x <= 15; ++x) {
		for (int y = 4; y <= 19; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	for (int x = 4; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);
	glBindTexture(GL_TEXTURE_2D, mapTexID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    NodeTypeToTextureIndex.emplace(ROAD_SOUTH_WEST, mapTexID);
}

void Map::createRoad8() {
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // R
		mapData[i * 3 + 1] = 200; // G
		mapData[i * 3 + 2] = 0;   // B
	}
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 19; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	for (int x = 4; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);
	glBindTexture(GL_TEXTURE_2D, mapTexID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    NodeTypeToTextureIndex.emplace(WEST_EAST_SOUTH, mapTexID);
}

void Map::createRoad9() {
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // R
		mapData[i * 3 + 1] = 200; // G
		mapData[i * 3 + 2] = 0;   // B
	}
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 19; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	for (int x = 0; x <= 15; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);
	glBindTexture(GL_TEXTURE_2D, mapTexID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    NodeTypeToTextureIndex.emplace(WEST_EAST_NORTH, mapTexID);
}

void Map::createRoad10() {
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // R
		mapData[i * 3 + 1] = 200; // G
		mapData[i * 3 + 2] = 0;   // B
	}
	for (int x = 0; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
    GLuint mapTexID;
	glGenTextures(1, &mapTexID);
	glBindTexture(GL_TEXTURE_2D, mapTexID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    NodeTypeToTextureIndex.emplace(NORTH_SOUTH_WEST, mapTexID);
}

void Map::createRoad11() {
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // R
		mapData[i * 3 + 1] = 200; // G
		mapData[i * 3 + 2] = 0;   // B
	}
	for (int x = 0; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	for (int x = 4; x <= 15; ++x) {
		for (int y = 4; y <= 19; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // R
			mapData[index + 1] = 128; // G
			mapData[index + 2] = 128; // B
		}
	}
	// Create and upload map texture
    GLuint mapTexID;
	glGenTextures(1, &mapTexID);
	glBindTexture(GL_TEXTURE_2D, mapTexID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    NodeTypeToTextureIndex.emplace(NORTH_SOUTH_EAST, mapTexID);
}

void Map::createGrass() {
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // R
		mapData[i * 3 + 1] = 200; // G
		mapData[i * 3 + 2] = 0;   // B
	}
	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);
	glBindTexture(GL_TEXTURE_2D, mapTexID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, mapData);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	NodeTypeToTextureIndex.emplace(GRASS, mapTexID);
}

void Map::createBuilding1(){
	mat4 const offset = T(0, 0, 0);
	mat4 const scaling = S(0.75, 0.75, 0.75);
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_1, offset * scaling);

	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_1_2, offset * Ry(M_PI/2) * scaling);

	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_1_3, offset * Ry(M_PI) * scaling);

	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_1_4, offset * Ry(3*M_PI/2) * scaling);

	Model* model = LoadModel("cottage/Cottage_FREE.obj");

	BuildingNodeTypeToModel.emplace(BUILDING_1, model);
	BuildingNodeTypeToModel.emplace(BUILDING_1_2, model);
	BuildingNodeTypeToModel.emplace(BUILDING_1_3, model);
	BuildingNodeTypeToModel.emplace(BUILDING_1_4, model);

	GLuint tex;
	LoadTGATextureSimple("cottage/Cottage_Dirt_Base_Color.tga", &tex);
	NodeTypeToTextureIndex.emplace(BUILDING_1, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_1_2, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_1_3, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_1_4, tex);
}

void Map::createBuilding2(){
	mat4 const offset = T(0, -1, 0);
	mat4 const scaling = S(1.5, 1.5, 1.5);
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_2, offset * scaling);

	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_2_2, offset * Ry(M_PI/2) * scaling);

	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_2_3, offset * Ry(M_PI) * scaling);

	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_2_4, offset * Ry(3*M_PI/2) * scaling);


	Model* model = LoadModel("watch-tower/Wooden-Watch-Tower/wooden_watch_tower.obj");

	BuildingNodeTypeToModel.emplace(BUILDING_2, model);
	BuildingNodeTypeToModel.emplace(BUILDING_2_2, model);
	BuildingNodeTypeToModel.emplace(BUILDING_2_3, model);
	BuildingNodeTypeToModel.emplace(BUILDING_2_4, model);

	GLuint tex;
	LoadTGATextureSimple("watch-tower/Wooden-Watch-Tower/textures/Wood_Tower_Col.tga", &tex);
	NodeTypeToTextureIndex.emplace(BUILDING_2, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_2_2, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_2_3, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_2_4, tex);
}

void Map::createBuilding3(){
	mat4 const offset = T(0, 0, 0);
	mat4 const scaling = S(0.03, 0.03, 0.03);
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_3, offset * scaling);

	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_3_2, offset * Ry(M_PI/2) * scaling);

	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_3_3, offset * Ry(M_PI) * scaling);

	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_3_4, offset * Ry(3*M_PI/2) * scaling);

	Model* model = LoadModel("Old_House/Old_House_Files/Old_House.obj");

	BuildingNodeTypeToModel.emplace(BUILDING_3, model);
	BuildingNodeTypeToModel.emplace(BUILDING_3_2, model);
	BuildingNodeTypeToModel.emplace(BUILDING_3_3, model);
	BuildingNodeTypeToModel.emplace(BUILDING_3_4, model);

	GLuint tex;
	LoadTGATextureSimple("Old_House/Old_House_Texture/House_body.tga", &tex);
	NodeTypeToTextureIndex.emplace(BUILDING_3, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_3_2, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_3_3, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_3_4, tex);
}

void Map::createBuilding4(){
	mat4 const offset = T(0, 0, 0);
	mat4 const scaling = S(2, 2, 2);
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_4, offset * scaling);

	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_4_2, offset * Ry(M_PI/2) * scaling);

	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_4_3, offset * Ry(M_PI) * scaling);

	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_4_4, offset * Ry(3*M_PI/2) * scaling);
	
	Model* model = LoadModel("WoodHouse/WoodHouse.obj");

	BuildingNodeTypeToModel.emplace(BUILDING_4, model);
	BuildingNodeTypeToModel.emplace(BUILDING_4_2, model);
	BuildingNodeTypeToModel.emplace(BUILDING_4_3, model);
	BuildingNodeTypeToModel.emplace(BUILDING_4_4, model);

	GLuint tex;
	LoadTGATextureSimple("WoodHouse/Diffuse.tga", &tex);
	NodeTypeToTextureIndex.emplace(BUILDING_4, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_4_2, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_4_3, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_4_4, tex);

}

void Map::CreateRenderObjects(){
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
		vec2(0.0f,1.0f),
		vec2(1.0f,0.0f), 
		vec2(1.0f,1.0f)
	};
	GLuint indices[] =
	{
	0, 1, 2, 1, 3, 2
	};

	Model* tileModel = LoadDataToModel(vertices2, vertex_normals, tex_coords, NULL, indices, 4, 6);


	for (size_t x = 0; x < gridWidth; x++)
	{
		for (size_t y = 0; y < gridHeight; y++)
		{
			if (this->IsRoad(x, y) || this->GetNode(x, y) == GRASS) {
				mat4 mtvMatrix = T(x * 12.0f, 0.0f, y * 12.0f);
				Texture tex;
				tex.texUnit = GL_TEXTURE0;
				tex.texture = this->GetTexture(x, y);
				GroundTile r = GroundTile(tileModel, mtvMatrix, mainShader, shadowShader, tex);
				tiles.emplace_back(r);
				if (this->GetNode(x, y) != GRASS)
					roadCount++;
			} else {

				mat4 mtvMatrix = T(x * 12.0f, 0.0f, y * 12.0f);
				Texture tex;
				tex.texUnit = GL_TEXTURE0;
				tex.texture = this->GetGrass();
				GroundTile r = GroundTile(tileModel, mtvMatrix, mainShader, shadowShader, tex);
				tiles.emplace_back(r);

				// Then building
				tex.texture = this->GetTexture(x, y);
				mtvMatrix = mtvMatrix * BuildingNodeTypeToOffRotScaleMatrix.at(this->GetNode(x, y));
				Building b = Building(BuildingNodeTypeToModel.at(this->GetNode(x, y)), mtvMatrix, mainShader, shadowShader, tex);
				buildings.emplace_back(b);
			}
		}
	}
}
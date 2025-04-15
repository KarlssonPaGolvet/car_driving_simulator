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
}

void Map::createRoad1() {
	for (int i = 0; i < gridWidth * gridHeight; ++i) {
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
	for (int i = 0; i < gridWidth * gridHeight; ++i) {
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
	for (int i = 0; i < gridWidth * gridHeight; ++i) {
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
	for (int i = 0; i < gridWidth * gridHeight; ++i) {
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
	for (int i = 0; i < gridWidth * gridHeight; ++i) {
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
	for (int i = 0; i < gridWidth * gridHeight; ++i) {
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
	for (int i = 0; i < gridWidth * gridHeight; ++i) {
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
	for (int i = 0; i < gridWidth * gridHeight; ++i) {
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
	for (int i = 0; i < gridWidth * gridHeight; ++i) {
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
	for (int i = 0; i < gridWidth * gridHeight; ++i) {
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
	for (int i = 0; i < gridWidth * gridHeight; ++i) {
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
	for (int i = 0; i < gridWidth * gridHeight; ++i) {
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
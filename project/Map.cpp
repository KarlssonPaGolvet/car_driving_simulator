#include "Map.h"

// Initializes all node types (roads, grass, buildings)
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

// Reads the next valid (non-empty and non-comment) line from the file.
// Returns true if a valid line is found, false if end of file is reached.
bool Map::GetNextValidLine(std::ifstream& file, std::string& line, int& lineNumber) const {
    while (getline(file, line)) {
        lineNumber++;
        if (line.substr(0, 2) == "//") {
            printf("Comment on line %d\n", lineNumber);
            continue;
        } else if (line.empty()) {
            printf("Empty line on line %d\n", lineNumber);
            continue;
        }
        return true;
    }
    return false;
}

// Creates a vertical road (north-south direction) on the map and generates a texture for it.
void Map::createRoad1() {
	// Fill the entire mapData array with green color (RGB: 0, 200, 0) — representing grass background.
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // Red channel
		mapData[i * 3 + 1] = 200; // Green channel
		mapData[i * 3 + 2] = 0;   // Blue channel
	}

	// Overlay a vertical gray road (RGB: 128, 128, 128) in a rectangular region.
	// This loop paints a vertical strip from x = 0 to 19, y = 4 to 15 with road color.
	for (int x = 0; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);					 // Generate a texture ID
	glBindTexture(GL_TEXTURE_2D, mapTexID);			 // Bind it as a 2D texture
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0, 
			 	 GL_RGB, GL_UNSIGNED_BYTE, mapData); // Upload RGB pixel data

	// Set filtering options for the texture
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	// Associate the generated texture with the ROAD_NORTH_SOUTH node type
	NodeTypeToTextureIndex.emplace(ROAD_NORTH_SOUTH, mapTexID);
}

// Creates a horizontal road (east-west direction) on the map and generates a texture for it.
void Map::createRoad2() {
	// Fill the entire mapData array with green color (RGB: 0, 200, 0) — representing grass background.
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // Red channel
		mapData[i * 3 + 1] = 200; // Green channel
		mapData[i * 3 + 2] = 0;   // Blue channel
	}

	// Overlay a horizontal gray road (RGB: 128, 128, 128) in a rectangular region.
	// This loop paints a horizontal strip from x = 4 to 15, y = 0 to 19 with road color.
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 19; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);					 // Generate a texture ID
	glBindTexture(GL_TEXTURE_2D, mapTexID);			 // Bind it as a 2D texture
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0, 
				 GL_RGB, GL_UNSIGNED_BYTE, mapData); // Upload RGB pixel data

	// Set filtering options for the texture
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	// Associate the generated texture with the ROAD_EAST_WEST node type
	NodeTypeToTextureIndex.emplace(ROAD_EAST_WEST, mapTexID);
}

// Creates a crossroad (intersection of horizontal and vertical roads) and generates a corresponding texture.
void Map::createRoad3() {
	// Fill the entire mapData array with green color (RGB: 0, 200, 0) — representing grass background.
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // Red channel
		mapData[i * 3 + 1] = 200; // Green channel
		mapData[i * 3 + 2] = 0;   // Blue channel
	}

	// Draw a vertical gray road (RGB: 128, 128, 128) spanning x = 4 to 15 and y = 0 to 19.
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 19; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Draw a horizontal gray road (RGB: 128, 128, 128) spanning x = 0 to 19 and y = 4 to 15.
	for (int x = 0; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);                        // Generate a texture ID
	glBindTexture(GL_TEXTURE_2D, mapTexID);             // Bind it as a 2D texture
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0,
	             GL_RGB, GL_UNSIGNED_BYTE, mapData);    // Upload RGB pixel data

	// Set filtering options for the texture
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	// Associate the generated texture with the ROAD_CROSS node type
	NodeTypeToTextureIndex.emplace(ROAD_CROSS, mapTexID);
}

// Creates a corner road (north to east turn) and generates a corresponding texture.
void Map::createRoad4() {
	// Fill the entire mapData array with green color (RGB: 0, 200, 0) — representing grass background.
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // Red channel
		mapData[i * 3 + 1] = 200; // Green channel
		mapData[i * 3 + 2] = 0;   // Blue channel
	}

	// Draw a vertical gray road (RGB: 128, 128, 128) spanning x = 4 to 15 and y = 0 to 15.
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Draw a horizontal gray road (RGB: 128, 128, 128) spanning x = 0 to 15 and y = 4 to 15.
	for (int x = 0; x <= 15; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);                        // Generate a texture ID
	glBindTexture(GL_TEXTURE_2D, mapTexID);             // Bind it as a 2D texture
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0,
	             GL_RGB, GL_UNSIGNED_BYTE, mapData);    // Upload RGB pixel data

	// Set filtering options for the texture
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	// Associate the generated texture with the ROAD_NORTH_EAST node type
	NodeTypeToTextureIndex.emplace(ROAD_NORTH_EAST, mapTexID);
}

// Creates a corner road (south to east turn) and generates a corresponding texture.
void Map::createRoad5() {
	// Fill the entire mapData array with green color (RGB: 0, 200, 0) — representing grass background.
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // Red channel
		mapData[i * 3 + 1] = 200; // Green channel
		mapData[i * 3 + 2] = 0;   // Blue channel
	}

	// Draw a vertical gray road (RGB: 128, 128, 128) spanning x = 4 to 15 and y = 0 to 15.
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Draw a horizontal gray road (RGB: 128, 128, 128) spanning x = 4 to 19 and y = 4 to 15.
	for (int x = 4; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);                        // Generate a texture ID
	glBindTexture(GL_TEXTURE_2D, mapTexID);             // Bind it as a 2D texture
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0,
	             GL_RGB, GL_UNSIGNED_BYTE, mapData);    // Upload RGB pixel data

	// Set filtering options for the texture
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	// Associate the generated texture with the ROAD_SOUTH_EAST node type
	NodeTypeToTextureIndex.emplace(ROAD_SOUTH_EAST, mapTexID);
}

// Creates a corner road (north to west turn) and generates a corresponding texture.
void Map::createRoad6() {
	// Fill the entire mapData array with green color (RGB: 0, 200, 0) — representing grass background.
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // Red channel
		mapData[i * 3 + 1] = 200; // Green channel
		mapData[i * 3 + 2] = 0;   // Blue channel
	}

	// Draw a vertical gray road (RGB: 128, 128, 128) spanning x = 4 to 15 and y = 4 to 19.
	for (int x = 4; x <= 15; ++x) {
		for (int y = 4; y <= 19; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Draw a horizontal gray road (RGB: 128, 128, 128) spanning x = 0 to 15 and y = 4 to 15.
	for (int x = 0; x <= 15; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);                        // Generate a texture ID
	glBindTexture(GL_TEXTURE_2D, mapTexID);             // Bind it as a 2D texture
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0,
	             GL_RGB, GL_UNSIGNED_BYTE, mapData);    // Upload RGB pixel data

	// Set filtering options for the texture
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	// Associate the generated texture with the ROAD_NORTH_WEST node type
	NodeTypeToTextureIndex.emplace(ROAD_NORTH_WEST, mapTexID);
}

// Creates a corner road (south to west turn) and generates a corresponding texture.
void Map::createRoad7() {
	// Fill the entire mapData array with green color (RGB: 0, 200, 0) — representing grass background.
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // Red channel
		mapData[i * 3 + 1] = 200; // Green channel
		mapData[i * 3 + 2] = 0;   // Blue channel
	}

	// Draw a vertical gray road (RGB: 128, 128, 128) spanning x = 4 to 15 and y = 4 to 19.
	for (int x = 4; x <= 15; ++x) {
		for (int y = 4; y <= 19; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Draw a horizontal gray road (RGB: 128, 128, 128) spanning x = 4 to 19 and y = 4 to 15.
	for (int x = 4; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);                        // Generate a texture ID
	glBindTexture(GL_TEXTURE_2D, mapTexID);             // Bind it as a 2D texture
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0,
	             GL_RGB, GL_UNSIGNED_BYTE, mapData);    // Upload RGB pixel data

	// Set filtering options for the texture
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	// Associate the generated texture with the ROAD_SOUTH_WEST node type
	NodeTypeToTextureIndex.emplace(ROAD_SOUTH_WEST, mapTexID);
}

// Creates a T-junction road (west, east, and south) and generates a corresponding texture.
void Map::createRoad8() {
	// Fill the entire mapData array with green color (RGB: 0, 200, 0) — representing grass background.
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // Red channel
		mapData[i * 3 + 1] = 200; // Green channel
		mapData[i * 3 + 2] = 0;   // Blue channel
	}

	// Draw a vertical gray road (RGB: 128, 128, 128) spanning x = 4 to 15 and y = 0 to 19.
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 19; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Draw a horizontal gray road (RGB: 128, 128, 128) spanning x = 4 to 19 and y = 4 to 15.
	for (int x = 4; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);                        // Generate a texture ID
	glBindTexture(GL_TEXTURE_2D, mapTexID);             // Bind it as a 2D texture
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0,
	             GL_RGB, GL_UNSIGNED_BYTE, mapData);    // Upload RGB pixel data

	// Set filtering options for the texture
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	// Associate the generated texture with the WEST_EAST_SOUTH node type
	NodeTypeToTextureIndex.emplace(WEST_EAST_SOUTH, mapTexID);
}

// Creates a T-junction road (west, east, and north) and generates a corresponding texture.
void Map::createRoad9() {
	// Fill the entire mapData array with green color (RGB: 0, 200, 0) — representing grass background.
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // Red channel
		mapData[i * 3 + 1] = 200; // Green channel
		mapData[i * 3 + 2] = 0;   // Blue channel
	}

	// Draw a vertical gray road (RGB: 128, 128, 128) spanning x = 4 to 15 and y = 0 to 19.
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 19; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Draw a horizontal gray road (RGB: 128, 128, 128) spanning x = 0 to 15 and y = 4 to 15.
	for (int x = 0; x <= 15; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);                        // Generate a texture ID
	glBindTexture(GL_TEXTURE_2D, mapTexID);             // Bind it as a 2D texture
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0,
	             GL_RGB, GL_UNSIGNED_BYTE, mapData);    // Upload RGB pixel data

	// Set filtering options for the texture
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	// Associate the generated texture with the WEST_EAST_NORTH node type
	NodeTypeToTextureIndex.emplace(WEST_EAST_NORTH, mapTexID);
}

// Creates a T-junction road (north, south, and west) and generates a corresponding texture.
void Map::createRoad10() {
	// Fill the entire mapData array with green color (RGB: 0, 200, 0) — representing grass background.
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // Red channel
		mapData[i * 3 + 1] = 200; // Green channel
		mapData[i * 3 + 2] = 0;   // Blue channel
	}

	// Draw a horizontal gray road (RGB: 128, 128, 128) spanning x = 0 to 19 and y = 4 to 15.
	for (int x = 0; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Draw a vertical gray road (RGB: 128, 128, 128) spanning x = 4 to 15 and y = 0 to 15.
	for (int x = 4; x <= 15; ++x) {
		for (int y = 0; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);                        // Generate a texture ID
	glBindTexture(GL_TEXTURE_2D, mapTexID);             // Bind it as a 2D texture
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0,
	             GL_RGB, GL_UNSIGNED_BYTE, mapData);    // Upload RGB pixel data

	// Set filtering options for the texture
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	// Associate the generated texture with the NORTH_SOUTH_WEST node type
	NodeTypeToTextureIndex.emplace(NORTH_SOUTH_WEST, mapTexID);
}

// Creates a T-junction road (north, south, and east) and generates a corresponding texture.
void Map::createRoad11() {
	// Fill the entire mapData array with green color (RGB: 0, 200, 0) — representing grass background.
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // Red channel
		mapData[i * 3 + 1] = 200; // Green channel
		mapData[i * 3 + 2] = 0;   // Blue channel
	}

	// Draw a horizontal gray road (RGB: 128, 128, 128) spanning x = 0 to 19 and y = 4 to 15.
	for (int x = 0; x <= 19; ++x) {
		for (int y = 4; y <= 15; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Draw a vertical gray road (RGB: 128, 128, 128) spanning x = 4 to 15 and y = 4 to 19.
	for (int x = 4; x <= 15; ++x) {
		for (int y = 4; y <= 19; ++y) {
			int index = (y * gridWidth + x) * 3;
			mapData[index + 0] = 128; // Red channel
			mapData[index + 1] = 128; // Green channel
			mapData[index + 2] = 128; // Blue channel
		}
	}

	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);                        // Generate a texture ID
	glBindTexture(GL_TEXTURE_2D, mapTexID);             // Bind it as a 2D texture
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0,
	             GL_RGB, GL_UNSIGNED_BYTE, mapData);    // Upload RGB pixel data

	// Set filtering options for the texture
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	// Associate the generated texture with the NORTH_SOUTH_EAST node type
	NodeTypeToTextureIndex.emplace(NORTH_SOUTH_EAST, mapTexID);
}

// Creates a grass texture covering the entire map.
void Map::createGrass() {
	// Fill the entire mapData array with green color (RGB: 0, 200, 0) — representing grass background.
	for (uint i = 0; i < gridWidth * gridHeight; ++i) {
		mapData[i * 3 + 0] = 0;   // Red channel
		mapData[i * 3 + 1] = 200; // Green channel
		mapData[i * 3 + 2] = 0;   // Blue channel
	}

	// Create and upload map texture
	GLuint mapTexID;
	glGenTextures(1, &mapTexID);                        // Generate a texture ID
	glBindTexture(GL_TEXTURE_2D, mapTexID);             // Bind it as a 2D texture
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, gridWidth, gridHeight, 0,
	             GL_RGB, GL_UNSIGNED_BYTE, mapData);    // Upload RGB pixel data

	// Set filtering options for the texture
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	// Associate the generated texture with the GRASS node type
	NodeTypeToTextureIndex.emplace(GRASS, mapTexID);
}

// Sets up transformations, model, and texture for Building Type 1 and its rotations.
void Map::createBuilding1() {
	// Define an offset (no translation) and a uniform scaling transformation.
	mat4 const offset = T(0, 0, 0);                       // Translation matrix (no offset)
	mat4 const scaling = S(0.75, 0.75, 0.75);             // Scaling matrix to shrink the model to 75%

	// Insert transformation matrices for all four rotations of Building 1.
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_1,     offset * scaling);                     // Original orientation
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_1_2,   offset * Ry(M_PI/2) * scaling);        // 90 degrees
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_1_3,   offset * Ry(M_PI) * scaling);          // 180 degrees
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_1_4,   offset * Ry(3*M_PI/2) * scaling);      // 270 degrees

	// Load the 3D model for the building from an .obj file.
	Model* model = LoadModel("cottage/Cottage_FREE.obj");

	// Associate all Building 1 rotations with the same model.
	BuildingNodeTypeToModel.emplace(BUILDING_1,   model);
	BuildingNodeTypeToModel.emplace(BUILDING_1_2, model);
	BuildingNodeTypeToModel.emplace(BUILDING_1_3, model);
	BuildingNodeTypeToModel.emplace(BUILDING_1_4, model);

	// Load the texture from a TGA file for the building.
	GLuint tex;
	LoadTGATextureSimple("cottage/Cottage_Dirt_Base_Color.tga", &tex);

	// Assign the texture to each rotation variant of Building 1.
	NodeTypeToTextureIndex.emplace(BUILDING_1,   tex);
	NodeTypeToTextureIndex.emplace(BUILDING_1_2, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_1_3, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_1_4, tex);

	// Assign the scaling to each rotation variant of Building 1.
	BuildingNodeTypeToScaling.emplace(BUILDING_1,   vec3(0.75, 0.75, 0.75));
	BuildingNodeTypeToScaling.emplace(BUILDING_1_2, vec3(0.75, 0.75, 0.75));
	BuildingNodeTypeToScaling.emplace(BUILDING_1_3, vec3(0.75, 0.75, 0.75));
	BuildingNodeTypeToScaling.emplace(BUILDING_1_4, vec3(0.75, 0.75, 0.75));

	// Assign the scaling to each rotation variant of Building 1.
	BuildingNodeTypeToOffset.emplace(BUILDING_1,   vec3(0, 0, 0));
	BuildingNodeTypeToOffset.emplace(BUILDING_1_2, vec3(0, 0, 0));
	BuildingNodeTypeToOffset.emplace(BUILDING_1_3, vec3(0, 0, 0));
	BuildingNodeTypeToOffset.emplace(BUILDING_1_4, vec3(0, 0, 0));

	// Associate the rotation for all four rotated variants of Building 1.
	BuildingNodeTypeToRotation.emplace(BUILDING_1,   0);
	BuildingNodeTypeToRotation.emplace(BUILDING_1_2, M_PI/2);
	BuildingNodeTypeToRotation.emplace(BUILDING_1_3, M_PI);
	BuildingNodeTypeToRotation.emplace(BUILDING_1_4, 3*M_PI/2);

}

// Sets up transformations, model, and texture for Building Type 2 and its rotations.
void Map::createBuilding2() {
	// Define a downward offset and a uniform scaling transformation.
	mat4 const offset = T(0, -1, 0);                      // Translation matrix (moves the model down by 1 unit on Y-axis)
	mat4 const scaling = S(1.5, 1.5, 1.5);                // Scaling matrix to enlarge the model to 150%

	// Insert transformation matrices for all four rotations of Building 2.
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_2,     offset * scaling);                     // Original orientation
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_2_2,   offset * Ry(M_PI/2) * scaling);        // 90 degrees
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_2_3,   offset * Ry(M_PI) * scaling);          // 180 degrees
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_2_4,   offset * Ry(3*M_PI/2) * scaling);      // 270 degrees

	// Load the 3D model for the building from an .obj file.
	Model* model = LoadModel("watch-tower/Wooden-Watch-Tower/wooden_watch_tower.obj");

	// Associate all Building 2 rotations with the same model.
	BuildingNodeTypeToModel.emplace(BUILDING_2,   model);
	BuildingNodeTypeToModel.emplace(BUILDING_2_2, model);
	BuildingNodeTypeToModel.emplace(BUILDING_2_3, model);
	BuildingNodeTypeToModel.emplace(BUILDING_2_4, model);

	// Load the texture from a TGA file for the building.
	GLuint tex;
	LoadTGATextureSimple("watch-tower/Wooden-Watch-Tower/textures/Wood_Tower_Col.tga", &tex);

	// Assign the texture to each rotation variant of Building 2.
	NodeTypeToTextureIndex.emplace(BUILDING_2,   tex);
	NodeTypeToTextureIndex.emplace(BUILDING_2_2, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_2_3, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_2_4, tex);

	// Associate all Building 2 rotations with the same scaling.
	BuildingNodeTypeToScaling.emplace(BUILDING_2,   vec3(1.5, 1.5, 1.5));
	BuildingNodeTypeToScaling.emplace(BUILDING_2_2, vec3(1.5, 1.5, 1.5));
	BuildingNodeTypeToScaling.emplace(BUILDING_2_3, vec3(1.5, 1.5, 1.5));
	BuildingNodeTypeToScaling.emplace(BUILDING_2_4, vec3(1.5, 1.5, 1.5));

	// Associate all Building 2 rotations with the same offset.
	BuildingNodeTypeToOffset.emplace(BUILDING_2,   vec3(0, -1, 0));
	BuildingNodeTypeToOffset.emplace(BUILDING_2_2, vec3(0, -1, 0));
	BuildingNodeTypeToOffset.emplace(BUILDING_2_3, vec3(0, -1, 0));
	BuildingNodeTypeToOffset.emplace(BUILDING_2_4, vec3(0, -1, 0));

	// Associate the rotation for all four rotated variants of Building 2.
	BuildingNodeTypeToRotation.emplace(BUILDING_2,   0);
	BuildingNodeTypeToRotation.emplace(BUILDING_2_2, M_PI/2);
	BuildingNodeTypeToRotation.emplace(BUILDING_2_3, M_PI);
	BuildingNodeTypeToRotation.emplace(BUILDING_2_4, 3*M_PI/2);

}

// Sets up transformations, model, and texture for Building Type 3 and its rotations.
void Map::createBuilding3() {
	// Define a no-offset translation and a small uniform scaling transformation.
	mat4 const offset = T(0, 0, 0);                       // No translation applied
	mat4 const scaling = S(0.03, 0.03, 0.03);             // Scale down to 3% of the original size

	// Insert transformation matrices for all four rotations of Building 3.
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_3,     offset * scaling);                     // Original orientation
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_3_2,   offset * Ry(M_PI/2) * scaling);        // 90 degrees
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_3_3,   offset * Ry(M_PI) * scaling);          // 180 degrees
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_3_4,   offset * Ry(3*M_PI/2) * scaling);      // 270 degrees

	// Load the 3D model for the building from an .obj file.
	Model* model = LoadModel("Old_House/Old_House_Files/Old_House.obj");

	// Associate all Building 3 rotations with the same model.
	BuildingNodeTypeToModel.emplace(BUILDING_3,   model);
	BuildingNodeTypeToModel.emplace(BUILDING_3_2, model);
	BuildingNodeTypeToModel.emplace(BUILDING_3_3, model);
	BuildingNodeTypeToModel.emplace(BUILDING_3_4, model);

	// Load the texture from a TGA file for the building.
	GLuint tex;
	LoadTGATextureSimple("Old_House/Old_House_Texture/House_body.tga", &tex);

	// Assign the texture to each rotation variant of Building 3.
	NodeTypeToTextureIndex.emplace(BUILDING_3,   tex);
	NodeTypeToTextureIndex.emplace(BUILDING_3_2, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_3_3, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_3_4, tex);

	// Associate all Building 3 rotations with the same scaling.
	BuildingNodeTypeToScaling.emplace(BUILDING_3,   vec3(0.03, 0.03, 0.03));
	BuildingNodeTypeToScaling.emplace(BUILDING_3_2, vec3(0.03, 0.03, 0.03));
	BuildingNodeTypeToScaling.emplace(BUILDING_3_3, vec3(0.03, 0.03, 0.03));
	BuildingNodeTypeToScaling.emplace(BUILDING_3_4, vec3(0.03, 0.03, 0.03));

	// Associate all Building 3 rotations with the same offset.
	BuildingNodeTypeToOffset.emplace(BUILDING_3,   vec3(0, 0, 0));
	BuildingNodeTypeToOffset.emplace(BUILDING_3_2, vec3(0, 0, 0));
	BuildingNodeTypeToOffset.emplace(BUILDING_3_3, vec3(0, 0, 0));
	BuildingNodeTypeToOffset.emplace(BUILDING_3_4, vec3(0, 0, 0));

	// Associate the rotation for all four rotated variants of Building 3.
	BuildingNodeTypeToRotation.emplace(BUILDING_3,   0);
	BuildingNodeTypeToRotation.emplace(BUILDING_3_2, M_PI/2);
	BuildingNodeTypeToRotation.emplace(BUILDING_3_3, M_PI);
	BuildingNodeTypeToRotation.emplace(BUILDING_3_4, 3*M_PI/2);
}

// Sets up transformations, model, and texture for Building Type 4 and its rotated variants.
void Map::createBuilding4() {
	// Define a no-offset translation and a large uniform scaling transformation.
	mat4 const offset = T(0, 0, 0);                 // No translation applied
	mat4 const scaling = S(2, 2, 2);                // Uniformly scale up to 200% size

	// Store transformation matrices for Building 4 and its rotated variants.
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_4,     offset * scaling);                     // 0 degrees
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_4_2,   offset * Ry(M_PI/2) * scaling);        // 90 degrees
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_4_3,   offset * Ry(M_PI) * scaling);          // 180 degrees
	BuildingNodeTypeToOffRotScaleMatrix.emplace(BUILDING_4_4,   offset * Ry(3*M_PI/2) * scaling);      // 270 degrees

	// Load the 3D model for Building 4 from an .obj file.
	Model* model = LoadModel("WoodHouse/WoodHouse.obj");

	// Associate the model with all four rotated variants of Building 4.
	BuildingNodeTypeToModel.emplace(BUILDING_4,   model);
	BuildingNodeTypeToModel.emplace(BUILDING_4_2, model);
	BuildingNodeTypeToModel.emplace(BUILDING_4_3, model);
	BuildingNodeTypeToModel.emplace(BUILDING_4_4, model);

	// Load the texture from a TGA file.
	GLuint tex;
	LoadTGATextureSimple("WoodHouse/Diffuse.tga", &tex);

	// Assign the same texture to all variants of Building 4.
	NodeTypeToTextureIndex.emplace(BUILDING_4,   tex);
	NodeTypeToTextureIndex.emplace(BUILDING_4_2, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_4_3, tex);
	NodeTypeToTextureIndex.emplace(BUILDING_4_4, tex);

	// Associate the scaling with all four rotated variants of Building 4.
	BuildingNodeTypeToScaling.emplace(BUILDING_4,   vec3(2, 2, 2));
	BuildingNodeTypeToScaling.emplace(BUILDING_4_2, vec3(2, 2, 2));
	BuildingNodeTypeToScaling.emplace(BUILDING_4_3, vec3(2, 2, 2));
	BuildingNodeTypeToScaling.emplace(BUILDING_4_4, vec3(2, 2, 2));

	// Associate the offset with all four rotated variants of Building 4.
	BuildingNodeTypeToOffset.emplace(BUILDING_4,   vec3(0, 0, 0));
	BuildingNodeTypeToOffset.emplace(BUILDING_4_2, vec3(0, 0, 0));
	BuildingNodeTypeToOffset.emplace(BUILDING_4_3, vec3(0, 0, 0));
	BuildingNodeTypeToOffset.emplace(BUILDING_4_4, vec3(0, 0, 0));

	// Associate the rotation for all four rotated variants of Building 4.
	BuildingNodeTypeToRotation.emplace(BUILDING_4,   0);
	BuildingNodeTypeToRotation.emplace(BUILDING_4_2, M_PI/2);
	BuildingNodeTypeToRotation.emplace(BUILDING_4_3, M_PI);
	BuildingNodeTypeToRotation.emplace(BUILDING_4_4, 3*M_PI/2);
}

// Initializes and places ground tiles and buildings in the scene based on map data.
void Map::CreateRenderObjects() {
	// Define the vertices of a single square ground tile (quad), centered and flat on the XZ plane.
	vec3 vertices2[] =
	{
		vec3(-6.0f, 0.0f, -6.0f), // Bottom-left
		vec3(-6.0f, 0.0f,  6.0f), // Top-left
		vec3( 6.0f, 0.0f, -6.0f), // Bottom-right
		vec3( 6.0f, 0.0f,  6.0f)  // Top-right
	};

	// Define upward-pointing normals for each vertex (flat surface)
	vec3 vertex_normals[] =
	{
		vec3(0.0f, 1.0f, 0.0f),
		vec3(0.0f, 1.0f, 0.0f),
		vec3(0.0f, 1.0f, 0.0f),
		vec3(0.0f, 1.0f, 0.0f)
	};

	// Define texture coordinates for the quad
	vec2 tex_coords[] =
	{
		vec2(0.0f, 0.0f), // Bottom-left
		vec2(0.0f, 1.0f), // Top-left
		vec2(1.0f, 0.0f), // Bottom-right
		vec2(1.0f, 1.0f)  // Top-right
	};

	// Define two triangles using indices into the vertex array
	GLuint indices[] =
	{
		0, 1, 2,  // First triangle
		1, 3, 2   // Second triangle
	};

	// Create a model using the vertex, normal, texture, and index data
	Model* tileModel = LoadDataToModel(vertices2, vertex_normals, tex_coords, NULL, indices, 4, 6);

	// Loop over the entire grid
	for (size_t x = 0; x < gridWidth; x++) {
		for (size_t y = 0; y < gridHeight; y++) {

			// Check if the current cell is a road or grass tile
			if (this->IsRoad(x, y) || this->GetNode(x, y) == GRASS) {
				// Translate the tile to its world position
				mat4 mtvMatrix = T(x * 12.0f, 0.0f, y * 12.0f);

				// Assign the texture based on node type
				Texture tex;
				tex.texUnit = GL_TEXTURE0;
				tex.texture = this->GetTexture(x, y);

				// Create the ground tile and store it
				GroundTile r = GroundTile(tileModel, mtvMatrix, mainShader, shadowShader, tex);
				tiles.emplace_back(r);

				// Increment road count if it's a road (not grass)
				if (this->GetNode(x, y) != GRASS)
					roadCount++;
			} else {
				// Place grass tile beneath building
				mat4 mtvMatrix = T(x * 12.0f, 0.0f, y * 12.0f);
				Texture tex;
				tex.texUnit = GL_TEXTURE0;
				tex.texture = this->GetGrass();
				GroundTile r = GroundTile(tileModel, mtvMatrix, mainShader, shadowShader, tex);
				tiles.emplace_back(r);

				// Then add the building on top
				tex.texture = this->GetTexture(x, y); // Use building texture
				mtvMatrix = mtvMatrix * BuildingNodeTypeToOffRotScaleMatrix.at(this->GetNode(x, y)); // Apply building transformation
				Building b = Building(BuildingNodeTypeToModel.at(this->GetNode(x, y)), 
					mtvMatrix, {x * 12.0f, y * 12.0f}, mainShader, shadowShader, tex,
					BuildingNodeTypeToOffset.at(this->GetNode(x, y)), BuildingNodeTypeToScaling.at(this->GetNode(x, y)),
					BuildingNodeTypeToRotation.at(this->GetNode(x, y)));
				buildings.emplace_back(b);
			}
		}
	}
}

// Sets the main shader program and links attribute/uniform variable names used in the rendering pipeline.
void Map::SetMainShader(GLuint program,
    const char* vertexVariableName,
    const char* normalVariableName,
    const char* texCoordVariableName,
    const char* mtvMatrixVariableName,
    const char* colorVariableName,
    const char* textureToggleVariableName) {

    mainShader.program = program;                             			// Shader program ID
    mainShader.vertexVariableName = vertexVariableName;       			// Name of vertex position attribute in shader
    mainShader.normalVariableName = normalVariableName;       			// Name of normal attribute in shader
    mainShader.texCoordVariableName = texCoordVariableName;   			// Name of texture coordinate attribute in shader
    mainShader.mtvMatrixVariableName = mtvMatrixVariableName; 			// Name of model-to-view matrix uniform in shader
    mainShader.colorVariableName = colorVariableName;         			// Name of color uniform in shader
    mainShader.textureToggleVariableName = textureToggleVariableName; 	// Name of texture toggle uniform in shader
}

// Sets the shadow shader program and links the required attribute/uniform variable names.
void Map::SetShadowShader(GLuint program, const char* vertexVariableName, const char* mtvMatrixVariableName) {
    shadowShader.program = program;                             // Shader program ID used for shadow rendering
    shadowShader.vertexVariableName = vertexVariableName;       // Name of vertex position attribute in shadow shader
    shadowShader.mtvMatrixVariableName = mtvMatrixVariableName; // Name of model-to-view matrix uniform in shadow shader
}

// Renders all ground tiles and buildings in the scene.
void Map::Render() {
    // Render each ground tile (roads and grass)
    for (const auto& tile : tiles)
        tile.Render();

    // Render each building
    for (const auto& building : buildings)
        building.Render();
}

// Renders the buildings' geometry using the shadow shader (without textures).
void Map::RenderBuildingsShadow() {
    // Iterate through all buildings and render them without textures
    for (const auto& building : buildings)
        building.RenderNoTexture();
}

// Register buildings as collision objects
void Map::RegisterBuildingsCollision(CollisionHandler* colManager){
	for (const auto& building : buildings)
		colManager->AddBuildingCollisionObject(&building);
}

// Checks whether the node at coordinates (x, y) is a road (excluding grass).
bool Map::IsRoad(int x, int y) {
    return GetNode(x, y) < 100 && GetNode(x, y) != GRASS;
}

// Checks whether the node at coordinates (x, y) is a straight road segment
// (i.e., either horizontal or vertical).
bool Map::IsStraightRoad(int x, int y) {
    NodeType road = GetNode(x, y);
    return road == ROAD_EAST_WEST || road == ROAD_NORTH_SOUTH;
}

// Checks whether the node at a 1D grid index is a road (excluding grass).
bool Map::IsRoad1D(int index) {
    return GetNode1D(index) < 100 && GetNode1D(index) != GRASS;
}

// Loads map height, width, and grid content from a file.
// The file is expected to contain height and width on the first valid lines,
// followed by a grid of integers representing node types.
void Map::LoadMapFromFile(char* filePath) {
    std::ifstream file(filePath); // Open the file for reading

    // Check if the file was successfully opened
    if (!file.is_open()) {
        fprintf(stderr, "Error: Could not open map file: %s\n", filePath);
        return;
    }

    int lineNumber = 0;           // Track current line number for error reporting
    std::string line;             // Variable to hold each line of input

    // Parse map height from the first valid line
    if (GetNextValidLine(file, line, lineNumber)) {
        gridHeight = std::stoi(line); // Convert line to integer and assign to gridHeight
    } else {
        fprintf(stderr, "Error: Invalid map file, missing height.\n");
        file.close();
        return;
    }

    // Parse map width from the second valid line
    if (GetNextValidLine(file, line, lineNumber)) {
        gridWidth = std::stoi(line); // Convert line to integer and assign to gridWidth
    } else {
        fprintf(stderr, "Error: Invalid map file, missing width.\n");
        file.close();
        return;
    }

    // Allocate memory for the grid of NodeTypes
    grid = static_cast<NodeType*>(malloc(sizeof(NodeType) * gridHeight * gridWidth));

    // Read each row of the grid from the file
    int gridRow = 0;
    while (GetNextValidLine(file, line, lineNumber)) {
        std::istringstream ss(line); // Stream to parse space-separated integers
        int gridCol = 0;
        int num;

        // Read integers from the line, assigning them to the grid
        while (ss >> num) {
            // Check bounds to avoid overfilling the grid
            if (gridRow >= static_cast<int>(gridHeight) || gridCol >= static_cast<int>(gridWidth)) {
                fprintf(stderr, "Error: Grid data exceeds specified dimensions.\n");
                break;
            }
            grid[gridCol + gridWidth * gridRow] = static_cast<NodeType>(num); // Store node type
            gridCol++;
        }
        gridRow++;
    }

    file.close(); // Close the file after reading all data

    // Allocate memory for RGB map data (3 bytes per grid cell for RGB)
    mapData = static_cast<unsigned char*>(malloc(gridHeight * gridWidth * 3));
}

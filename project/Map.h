#pragma once    // Ensure the header is only included once during compilation

#include <fstream>                // For file I/O 
#include <sstream>                // For string stream operations 
#include <map>                    // For storing associations between NodeType and resources 
#include <vector>                 // For dynamic arrays
#include "GL_utilities.h"         // Custom OpenGL utility functions
#include "MicroGlut.h"            // GLUT wrapper for input and window handling
#include "objects/Building.h"     // Building class representing 3D static structures
#include "objects/GroundTile.h"   // GroundTile class representing single tiles
#include "LoadTGA.h"              // Functionality for loading TGA texture files
#include "CollisionHandler.h"     // Handles collision detection between objects

// Enum representing the types of nodes that can appear on the map grid.
// Values under 100 are terrain (e.g., roads, grass), 100+ are buildings.
enum NodeType {
    ROAD_CROSS = 0,
    ROAD_EAST_WEST = 1,
    ROAD_NORTH_SOUTH = 2,
    ROAD_NORTH_EAST = 3,
    ROAD_NORTH_WEST = 4,
    ROAD_SOUTH_EAST = 5,
    ROAD_SOUTH_WEST = 6,
    GRASS = 7, 
    WEST_EAST_SOUTH = 8, 
    WEST_EAST_NORTH = 9, 
    NORTH_SOUTH_WEST = 10, 
    NORTH_SOUTH_EAST = 11, 
    BUILDING_1 = 100, 
    BUILDING_2 = 101, 
    BUILDING_3 = 102,
    BUILDING_1_2 = 103,
    BUILDING_1_3 = 104,
    BUILDING_1_4 = 105, 
    BUILDING_2_2 = 106,
    BUILDING_2_3 = 107,
    BUILDING_2_4 = 108,
    BUILDING_3_2 = 109,
    BUILDING_3_3 = 110,
    BUILDING_3_4 = 111,
    BUILDING_4 = 112,
    BUILDING_4_2 = 113,
    BUILDING_4_3 = 114,
    BUILDING_4_4 = 115
};

// Manages a tile-based 2D map including roads, grass, and 3D buildings.
// Provides methods for loading from file, generating visual objects, and rendering.
class Map {
    // Dimensions of the grid (number of tiles vertically and horizontally)
    unsigned int gridHeight, gridWidth;

    // Flattened 2D array of node types (terrain/buildings)
    NodeType* grid;

    // Maps node types to their corresponding texture IDs (used for rendering)
    std::map<NodeType, GLuint> NodeTypeToTextureIndex {};

    // Maps building node types to their transform matrices (position, rotation, scale)
    std::map<NodeType, mat4> BuildingNodeTypeToOffRotScaleMatrix {};

    // Maps building node types to their loaded 3D models
    std::map<NodeType, Model*> BuildingNodeTypeToModel {};

    std::map<NodeType, vec3> BuildingNodeTypeToOffset {};
    std::map<NodeType, vec3> BuildingNodeTypeToScaling {};
    std::map<NodeType, float> BuildingNodeTypeToRotation {};

    // Raw RGB map texture data for generating road/grass textures
    unsigned char* mapData;

    // Renderable tiles (ground) and buildings
    std::vector<GroundTile> tiles;
    std::vector<Building> buildings;

    // Shaders used for main rendering and shadow rendering
    Shader mainShader;
    Shader shadowShader;

    // Counter for number of road tiles
    uint16_t roadCount{0};

    // Reads the next non-empty, non-comment line from the given file.
    // Returns true if a valid line was found.
    bool GetNextValidLine(std::ifstream& file, std::string& line, int& lineNumber) const;

    // Road/terrain creation methods (each defines a road variant)
    void createRoad1();
    void createRoad2();
    void createRoad3();
    void createRoad4();
    void createRoad5();
    void createRoad6();
    void createRoad7();
    void createRoad8();
    void createRoad9();
    void createRoad10();
    void createRoad11();

    // Creates the grass texture and tile type
    void createGrass();

    // Loads and registers different building models and their variants
    void createBuilding1();
    void createBuilding2();
    void createBuilding3();
    void createBuilding4();

public:
    // Returns the number of road tiles
    uint16_t RoadCount() const {
        return roadCount;
    }

    // Initializes internal data structures for all node types (textures/models)
    void CreateNodes();

    // Builds renderable tile/building objects from the map grid
    void CreateRenderObjects();

    // Assigns the main shader and its uniform variable names
    void SetMainShader(GLuint program,
        const char* vertexVariableName,
        const char* normalVariableName,
        const char* texCoordVariableName,
        const char* mtvMatrixVariableName,
        const char* colorVariableName,
        const char* textureToggleVariableName);

    // Assigns the shadow shader and its uniform variable names
    void SetShadowShader(GLuint program, const char* vertexVariableName, const char* mtvMatrixVariableName);

    // Renders all tiles and buildings using the main shader
    void Render();

    // Renders only buildings using the shadow shader (no textures)
    void RenderBuildingsShadow();

    // Register buildings as collision objects
    void RegisterBuildingsCollision(CollisionHandler* colManager);

    // Returns true if the tile at (x, y) is a road (not grass or building)
    bool IsRoad(int x, int y);

    // Returns true if the tile at (x, y) is a straight road (north-south or east-west)
    bool IsStraightRoad(int x, int y);

    // Returns true if the tile at the given 1D index is a road (not grass or building)
    bool IsRoad1D(int index);

    // Returns the texture for the tile at (x, y)
    GLuint GetTexture(int const x, int const y) {
        return NodeTypeToTextureIndex.at(GetNode(x, y));
    }

    // Returns the texture used for grass tiles
    GLuint GetGrass() {
        return NodeTypeToTextureIndex.at(GRASS);
    }

    // Returns a pointer to the raw node grid array
    NodeType* GetGrid() const {
        return grid;
    }

    // Returns map grid height in tiles
    unsigned int GetHeight() const {
        return gridHeight;
    }

    // Returns map grid width in tiles
    unsigned int GetWidth() const {
        return gridWidth;
    }

    // Returns the node type at (x, y)
    NodeType GetNode(unsigned int const x, unsigned int const y) const {
        return grid[x + y * gridWidth];
    }

    // Returns the node type at a 1D index into the grid
    NodeType GetNode1D(unsigned int const index) {
        return grid[index];
    }

    // Converts grid coordinates to world-space position (assuming each tile is 12x12 units)
    vec3 GetNodePosition(unsigned int const x, unsigned int const y) const {
        return vec3(x * 12.0f, 0.0f, y * 12.0f);
    }

    // Loads map dimensions and grid layout from a file
    void LoadMapFromFile(char* filePath);

    // Destructor: frees dynamically allocated memory
    ~Map() {
        delete[] grid;
        delete mapData;
    }
};

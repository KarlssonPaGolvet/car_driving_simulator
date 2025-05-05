#pragma once
#include <fstream>
#include <sstream>
#include <map>
#include <vector>

#include "GL_utilities.h"
#include "MicroGlut.h"
#include "objects/Building.h"
#include "objects/GroundTile.h"
#include "LoadTGA.h"

enum NodeType{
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

class Map{
    unsigned int gridHeight, gridWidth;
    NodeType* grid;
    std::map<NodeType, GLuint> NodeTypeToTextureIndex {}; // tiles + buildings
    std::map<NodeType, mat4> BuildingNodeTypeToOffRotScaleMatrix {}; // uuuh, name tbd...
    std::map<NodeType, Model*> BuildingNodeTypeToModel {}; // uuuh, name tbd...
    unsigned char *mapData; // RGB
    std::vector<GroundTile> tiles;
    std::vector<Building> buildings;
    Shader mainShader;
    Shader shadowShader;
    uint16_t roadCount{0};

    bool GetNextValidLine(std::ifstream& file, std::string& line, int& lineNumber) const {
        while (getline(file, line))
        {
            lineNumber++;
            if (line.substr(0, 2) == "//")
            {
                printf("Comment on line %d\n", lineNumber);
                continue;
            } else if (line.empty()){
                printf("Empty line on line %d\n", lineNumber);
                continue;
            }
            return true;
        }
        return false;
    }
    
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
    void createGrass();
    void createBuilding1();
    void createBuilding2();
    void createBuilding3();
    void createBuilding4();

public:
    uint16_t RoadCount() const {
        return roadCount;
    }

    void CreateNodes();

    void CreateRenderObjects();

    void SetMainShader(GLuint program,
        const char* vertexVariableName,
        const char* normalVariableName,
        const char* texCoordVariableName,
        const char* mtvMatrixVariableName,
        const char* colorVariableName,
        const char* textureToggleVariableName){
            mainShader.program = program;
            mainShader.vertexVariableName = vertexVariableName;
            mainShader.normalVariableName = normalVariableName;
            mainShader.texCoordVariableName = texCoordVariableName;
            mainShader.mtvMatrixVariableName = mtvMatrixVariableName;
            mainShader.colorVariableName = colorVariableName;
            mainShader.textureToggleVariableName = textureToggleVariableName;
        }

    void SetShadowShader(GLuint program, const char* vertexVariableName, const char* mtvMatrixVariableName){
            shadowShader.program = program;
            shadowShader.vertexVariableName = vertexVariableName;
            shadowShader.mtvMatrixVariableName = mtvMatrixVariableName;
        }

    void Render(){
        for (size_t i = 0; i < tiles.size(); i++)
        {
            tiles.at(i).Render();
        }
        for (size_t i = 0; i < buildings.size(); i++)
        {
            buildings.at(i).Render();
        }
        
    }

    void RenderBuildingsShadow(){
        for (size_t i = 0; i < buildings.size(); i++)
        {
            buildings.at(i).RenderNoTexture();
        }
        
    }

    bool IsRoad(int const x, int const y){
        return GetNode(x, y) < 100 && GetNode(x, y) != GRASS;
    }

    bool IsStraightRoad(int const x, int const y){
        NodeType const road = GetNode(x, y);
        return road == ROAD_EAST_WEST || road == ROAD_NORTH_SOUTH;
    }

    bool IsRoad1D(int const index){
        return GetNode1D(index) < 100 && GetNode1D(index) != GRASS;
    }

    GLuint GetTexture(int const x, int const y){
        return NodeTypeToTextureIndex.at(GetNode(x, y));
    }

    GLuint GetGrass(){
        return NodeTypeToTextureIndex.at(GRASS);
    }

    NodeType* GetGrid() const {
        return grid;
    }

    unsigned int GetHeight() const {
        return gridHeight;
    }

    unsigned int GetWidth() const {
        return gridWidth;
    }

    NodeType GetNode(unsigned int const x, unsigned int const y) const{
        return grid[x + y * gridWidth];
    }

    NodeType GetNode1D(unsigned int const index){
        return grid[index];
    }

    vec3 GetNodePosition(unsigned int const x, unsigned int const y) const {
        return vec3(x * 12.0f, 0.0f, y * 12.0f);
    }

    void LoadMapFromFile(char* filePath){
        std::ifstream file;
        file.open(filePath);

        if (file.is_open())
        {
            int lineNumber = 0;
            std::string line;
            if (GetNextValidLine(file, line, lineNumber)){
                // get Height
                gridHeight = std::stoi(line);
            } else {
                // invalid map file
            }


            if (GetNextValidLine(file, line, lineNumber)){
                // get Width
                gridWidth = std::stoi(line);
            } else {
                // invalid map file
            }

            grid = (NodeType*) malloc(sizeof(NodeType) * gridHeight * gridWidth);

            // grid
            int gridRow{0};
            while (GetNextValidLine(file, line, lineNumber)){
                std::istringstream ss(line);
                int gridCol{0};
                int num;
                while (ss >> num)
                {
                    /* code */
                    grid[gridCol + gridWidth * gridRow] = static_cast<NodeType>(num);
                    gridCol++;
                }
                gridRow++;
            }

        }
        else
        {
            // error
        }

        file.close();
        mapData = (unsigned char*) malloc(gridHeight * gridWidth * 3);
    }

    ~Map(){
        delete[] grid;
        delete mapData;
    }
};
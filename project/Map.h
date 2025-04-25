#include <fstream>
#include <sstream>
#include <map>

#include "GL_utilities.h"
#include "MicroGlut.h"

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
    std::map<NodeType, GLuint> NodeTypeToTextureIndex {};
    unsigned char *mapData; // RGB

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

public:
    void CreateNodes();

    bool IsRoad(int const x, int const y){
        return GetNode(x, y) < 100;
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
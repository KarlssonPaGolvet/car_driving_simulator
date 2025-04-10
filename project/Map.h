#include <fstream>
#include <sstream>

enum NodeType{
    ROAD_CROSS = 0,
    ROAD_EAST_WEST = 1,
    ROAD_NORTH_SOUTH = 2,
    ROAD_NORTH_EAST = 3,
    ROAD_NORTH_WEST = 4,
    ROAD_SOUTH_EAST = 5,
    ROAD_SOUTH_WEST = 6,
    BUILDING_1 = 7,
    BUILDING_2 = 8,
    GRASS = 9,
    WEST_EAST_SOUTH = 10,
    WEST_EAST_NORTH = 11,
    NORTH_SOUTH_WEST = 12,
    NORTH_SOUTH_EAST = 13,
    BUILDING_3 = 14
};

class Map{
    unsigned int gridHeight, gridWidth;
    NodeType* grid;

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

public:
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
     
    }

    ~Map(){
        delete[] grid;
    }
};
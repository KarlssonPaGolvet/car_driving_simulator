#include "Car.h"
#include "Map.h"
#include "algorithm"

enum rand_dir_options{
    NORTH,
    SOUTH,
    EAST,
    WEST
};

struct target_option {
    rand_dir_options dir;
    vec3 target;
    uint16_t row, col;
};

class AICar : public Car {
    Map* map;
    vec3 target;
    vec3 startPos;
    unsigned int startRow;
    unsigned int  startCol;
    unsigned int  targetRow;
    unsigned int  targetCol;
    rand_dir_options currDirr;
    double prevDist{0};

    vec3 GetRandomStartPos(Map* const map){
        // Figure out where to randomly position it from maps internal road network grid
        unsigned int startRoad = static_cast<unsigned int>((double(std::rand()) / double(RAND_MAX)) * map->RoadCount()) + 1;
        //printf("startRoad=%d\nroadCount=%d\n", startRoad, map->RoadCount());
        size_t currIndex{0};
        unsigned int gridSize = map->GetHeight() * map->GetWidth();
        while (startRoad)
        {
            if (map->IsRoad1D(++currIndex % gridSize))
                startRoad--;
        }
        
        // CurrIndex is target road, get row and column
        startRow = currIndex / map->GetWidth();
        startCol = currIndex % map->GetWidth();
  
        startPos = map->GetNodePosition(startCol, startRow);
        return startPos;
    }

    inline double distanceToTarget() const {
        return std::sqrt(std::pow(target.x - GetPosition().x, 2) + std::pow(target.z - GetPosition().z, 2));
    }

    inline vec3 randColor() const {
        return vec3(std::rand() / double(RAND_MAX), std::rand() / double(RAND_MAX), std::rand() / double(RAND_MAX));
    }

public:
    AICar(Model* const  model, Map* const map, double speed, Shader const mainShader, Shader const shadowShader) : AICar(model, map, speed, randColor(), mainShader, shadowShader) {}

    AICar(Model* const  model, Map* const map, double speed, vec3 const color, Shader const mainShader, Shader const shadowShader)
    : map{map}, Car(model, this->GetRandomStartPos(map), color, mainShader, shadowShader)
    {
        
        // CurrIndex is target road, get row and column
        unsigned int const row = startRow;
        unsigned int const col = startCol;

        std::vector<target_option> options;

        // Check if there is a road to the "EAST"
        if (row > 0 && map->IsRoad(col, row - 1) && (!map->IsStraightRoad(col, row) || (map->GetNode(col, row) == ROAD_EAST_WEST)))
        {
            target_option opt;
            opt.dir = EAST;
            unsigned int currRow = row - 1;
            while (currRow > 0 && map->IsStraightRoad(col, currRow))
            {
                currRow--;
            }
            // col, currRow is next intersection in north-bound direction
            opt.target = map->GetNodePosition(col, currRow);
            opt.row = currRow;
            opt.col = col;
            options.push_back(opt);
        }
        // Check if there is a road to the "south"
        if (col < map->GetWidth() - 1 && map->IsRoad(col + 1, row) && (!map->IsStraightRoad(col, row) || (map->GetNode(col, row) == ROAD_NORTH_SOUTH)))
        {
            target_option opt;
            opt.dir = NORTH;
            unsigned int  currCol = col + 1;
            while (currCol < map->GetWidth() - 1 && map->IsStraightRoad(currCol, row))
            {
                currCol++;
            }
            // col, currRow is next intersection in north-bound direction
            opt.target = map->GetNodePosition(currCol, row);
            opt.row = row;
            opt.col = currCol;
            options.push_back(opt);
        }
        // Check if there is a road to the "west"
        if (row < map->GetHeight() - 1 && map->IsRoad(col, row + 1) && (!map->IsStraightRoad(col, row) || (map->GetNode(col, row) == ROAD_EAST_WEST)))
        {
            target_option opt;
            opt.dir = WEST;
            unsigned int currRow = row + 1;
            while (currRow < map->GetHeight() - 1 && map->IsStraightRoad(col, currRow))
            {
                currRow++;
            }
            // col, currRow is next intersection in north-bound direction
            opt.target = map->GetNodePosition(col, currRow);
            opt.row = currRow;
            opt.col = col;
            options.push_back(opt);
        }
        // Check if there is a road to the "north"
        if (col > 0 && map->IsRoad(col - 1, row) && (!map->IsStraightRoad(col, row) || (map->GetNode(col, row) == ROAD_NORTH_SOUTH)))
        {
            target_option opt;
            opt.dir = SOUTH;
            unsigned int currCol = col - 1;
            while (currCol > 0 && map->IsStraightRoad(currCol, row))
            {
                currCol--;
            }
            // col, currRow is next intersection in north-bound direction
            opt.target = map->GetNodePosition(currCol, row);
            opt.row = row;
            opt.col = currCol;
            options.push_back(opt);
        }

        // Randomly pick one of the directional options 
        unsigned int const chosenIndex = static_cast<unsigned int>(((std::rand()) / double(RAND_MAX)) * options.size());
        target_option target = options.at(chosenIndex);

        switch (target.dir)
        {
            case NORTH:
                SetRotation(3 * M_PI / 2);
                break;
            
            case EAST:
                SetRotation(M_PI);
                break;

            case SOUTH:
                SetRotation(M_PI / 2);
                break;
            
            case WEST:
                SetRotation(0);
                break;
            default:
                break;
        }   
        
        
        this->currDirr = target.dir;
        this->target = target.target;
        this->prevDist = this->distanceToTarget();
        this->targetRow = target.row;
        this->targetCol = target.col;
    }

    void MoveForward(std::chrono::milliseconds time) {
        Car::MoveForward(time);
        double const newDist = this->distanceToTarget();
        if (newDist < .5 || newDist > prevDist)
        {
            //Set target as current position and figure out new target
            startCol = targetCol;
            startRow = targetRow;
            startPos = target;
            this->SetPosition(this->target.x, this->target.y, this->target.z);

            // CurrIndex is target road, get row and column
            unsigned int const row = startRow;
            unsigned int const col = startCol;

            std::vector<target_option> options;

            //printf("Arrived at intersection {%d, %d}, {%f, %f} with connections:\n", startCol, startRow, startPos.x, startPos.z);

            // Check if there is a road to the "EAST"
            if (row > 0 && map->IsRoad(col, row - 1) && (!map->IsStraightRoad(col, row) || (map->GetNode(col, row) == ROAD_EAST_WEST)))
            {
                target_option opt;
                opt.dir = EAST;
                unsigned int currRow = row - 1;
                while (currRow > 0 && map->IsStraightRoad(col, currRow))
                {
                    currRow--;
                }
                // col, currRow is next intersection in north-bound direction
                opt.target = map->GetNodePosition(col, currRow);
                opt.row = currRow;
                opt.col = col;
                options.push_back(opt);
                //printf("\tEAST to {%d, %d}, {%f, %f}\n", opt.col, opt.row, opt.target.x, opt.target.z);
            }
            // Check if there is a road to the "south"
            if (col < map->GetWidth() - 1 && map->IsRoad(col + 1, row) && (!map->IsStraightRoad(col, row) || (map->GetNode(col, row) == ROAD_NORTH_SOUTH)))
            {
                target_option opt;
                opt.dir = SOUTH;
                unsigned int currCol = col + 1;
                while (currCol < map->GetWidth() - 1 && map->IsStraightRoad(currCol, row))
                {
                    currCol++;
                }
                // col, currRow is next intersection in north-bound direction
                opt.target = map->GetNodePosition(currCol, row);
                opt.row = row;
                opt.col = currCol;
                options.push_back(opt);
                //printf("\tSOUTH to {%d, %d}, {%f, %f}\n", opt.col, opt.row, opt.target.x, opt.target.z);
            }
            // Check if there is a road to the "west"
            if (row < map->GetHeight() - 1 && map->IsRoad(col, row + 1) && (!map->IsStraightRoad(col, row) || (map->GetNode(col, row) == ROAD_EAST_WEST)))
            {
                target_option opt;
                opt.dir = WEST;
                unsigned int currRow = row + 1;
                while (currRow < map->GetHeight() - 1 && map->IsStraightRoad(col, currRow))
                {
                    currRow++;
                }
                // col, currRow is next intersection in north-bound direction
                opt.target = map->GetNodePosition(col, currRow);
                opt.row = currRow;
                opt.col = col;
                options.push_back(opt);
                //printf("\tWEST to {%d, %d}, {%f, %f}\n", opt.col, opt.row, opt.target.x, opt.target.z);
            }
            // Check if there is a road to the "north"
            if (col > 0 && map->IsRoad(col - 1, row) && (!map->IsStraightRoad(col, row) || (map->GetNode(col, row) == ROAD_NORTH_SOUTH)))
            {
                target_option opt;
                opt.dir = NORTH;
                unsigned int currCol = col - 1;
                while (currCol > 0 && map->IsStraightRoad(currCol, row))
                {
                    currCol--;
                }
                // col, currRow is next intersection in north-bound direction
                opt.target = map->GetNodePosition(currCol, row);
                opt.row = row;
                opt.col = currCol;
                options.push_back(opt);
                //printf("\tNORTH to {%d, %d}, {%f, %f}\n", opt.col, opt.row, opt.target.x, opt.target.z);
            }

            // If other options exist, remove the turn-around option;
            if (options.size() > 1){
                rand_dir_options reverse;
                switch (currDirr)
                {
                case NORTH:
                    reverse = SOUTH;
                    break;
                
                case EAST:
                reverse = WEST;
                break;

                case SOUTH:
                reverse = NORTH;
                break;

                case WEST:
                    reverse = EAST;
                    break;
                default:
                    break;
                }

                options.erase(std::remove_if(
                    options.begin(), options.end(),
                    [reverse](const target_option& x) { 
                        return x.dir == reverse;
                    }), options.end());
            }

            // Randomly pick one of the directional options 
            unsigned int const chosenIndex = static_cast<unsigned int>(((std::rand()) / double(RAND_MAX)) * options.size());
            target_option target = options.at(chosenIndex);

            switch (target.dir)
            {
            case NORTH:
                SetRotation(3 * M_PI / 2);
                //printf("+Picked NORTH, new forward {%f, %f, %f}\n", GetForwardDirection().x, GetForwardDirection().y, GetForwardDirection().z);
                break;
            
            case EAST:
                SetRotation(M_PI);
                //printf("+Picked EAST, new forward {%f, %f, %f}\n", GetForwardDirection().x, GetForwardDirection().y, GetForwardDirection().z);
                break;

            case SOUTH:
                SetRotation(M_PI / 2);
                //printf("+Picked SOUTH, new forward {%f, %f, %f}\n", GetForwardDirection().x, GetForwardDirection().y, GetForwardDirection().z);
                break;

            case WEST:
                SetRotation(0);
                //printf("+Picked WEST, new forward {%f, %f, %f}\n", GetForwardDirection().x, GetForwardDirection().y, GetForwardDirection().z);
                break;
            default:
                break;
            }   


            this->currDirr = target.dir;
            this->target = target.target;
            this->prevDist = this->distanceToTarget();
            this->targetRow = target.row;
            this->targetCol = target.col;
        } else {
            this->prevDist = newDist;
        }
        
    }

};
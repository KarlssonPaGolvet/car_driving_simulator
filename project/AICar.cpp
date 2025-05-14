#include "AICar.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

// Picks a random starting position from the road network
vec3 AICar::GetRandomStartPos(Map* const map) {
    // Pick a random road index
    unsigned int startRoad = static_cast<unsigned int>((double(std::rand()) / double(RAND_MAX)) * map->RoadCount()) + 1;
    size_t currIndex{0};
    unsigned int gridSize = map->GetHeight() * map->GetWidth();

    // Find the corresponding road tile in 1D map array
    while (startRoad) {
        if (map->IsRoad1D(++currIndex % gridSize))
            startRoad--;
    }

    // Convert 1D index to 2D grid coordinates
    startRow = currIndex / map->GetWidth();
    startCol = currIndex % map->GetWidth();
    startPos = map->GetNodePosition(startCol, startRow);

    return startPos;
}

// Returns Euclidean distance from the current position to the target
double AICar::distanceToTarget() const {
    return std::sqrt(std::pow(target.x - GetPosition().x, 2) +
                     std::pow(target.z - GetPosition().z, 2));
}

// Generates a random RGB color
vec3 AICar::randColor() const {
    return vec3(std::rand() / double(RAND_MAX),
                std::rand() / double(RAND_MAX),
                std::rand() / double(RAND_MAX));
}

// Constructor using a random color
AICar::AICar(Model* const model, Map* const map, double speed, Shader const mainShader, Shader const shadowShader)
    : AICar(model, map, speed, randColor(), mainShader, shadowShader) {}

// Constructor using a given color and setting up AI logic
AICar::AICar(Model* const model, Map* const map, double speed, vec3 const color, Shader const mainShader, Shader const shadowShader)
    : map{map}, Car(model, this->GetRandomStartPos(map), color, mainShader, shadowShader)
{
    // Current position on the grid
    unsigned int const row = startRow;
    unsigned int const col = startCol;
    std::vector<target_option> options;

    // Determine possible directions based on the map layout

    // EAST
    if (row > 0 && map->IsRoad(col, row - 1) &&
        (!map->IsStraightRoad(col, row) || map->GetNode(col, row) == ROAD_EAST_WEST)) {
        target_option opt{EAST};
        unsigned int currRow = row - 1;
        while (currRow > 0 && map->IsStraightRoad(col, currRow)) currRow--;
        opt.target = map->GetNodePosition(col, currRow);
        opt.row = currRow;
        opt.col = col;
        options.push_back(opt);
    }

    // NORTH
    if (col < map->GetWidth() - 1 && map->IsRoad(col + 1, row) &&
        (!map->IsStraightRoad(col, row) || map->GetNode(col, row) == ROAD_NORTH_SOUTH)) {
        target_option opt{NORTH};
        unsigned int currCol = col + 1;
        while (currCol < map->GetWidth() - 1 && map->IsStraightRoad(currCol, row)) currCol++;
        opt.target = map->GetNodePosition(currCol, row);
        opt.row = row;
        opt.col = currCol;
        options.push_back(opt);
    }

    // WEST
    if (row < map->GetHeight() - 1 && map->IsRoad(col, row + 1) &&
        (!map->IsStraightRoad(col, row) || map->GetNode(col, row) == ROAD_EAST_WEST)) {
        target_option opt{WEST};
        unsigned int currRow = row + 1;
        while (currRow < map->GetHeight() - 1 && map->IsStraightRoad(col, currRow)) currRow++;
        opt.target = map->GetNodePosition(col, currRow);
        opt.row = currRow;
        opt.col = col;
        options.push_back(opt);
    }

    // SOUTH
    if (col > 0 && map->IsRoad(col - 1, row) &&
        (!map->IsStraightRoad(col, row) || map->GetNode(col, row) == ROAD_NORTH_SOUTH)) {
        target_option opt{SOUTH};
        unsigned int currCol = col - 1;
        while (currCol > 0 && map->IsStraightRoad(currCol, row)) currCol--;
        opt.target = map->GetNodePosition(currCol, row);
        opt.row = row;
        opt.col = currCol;
        options.push_back(opt);
    }

    // Randomly select a direction and set rotation accordingly
    unsigned int const chosenIndex = static_cast<unsigned int>((std::rand() / double(RAND_MAX)) * options.size());
    target_option target = options.at(chosenIndex);

    switch (target.dir) {
        case NORTH: SetRotation(3 * M_PI / 2); break;
        case EAST:  SetRotation(M_PI); break;
        case SOUTH: SetRotation(M_PI / 2); break;
        case WEST:  SetRotation(0); break;
    }

    currDirr = target.dir;
    this->target = target.target;
    prevDist = distanceToTarget();
    targetRow = target.row;
    targetCol = target.col;
}

// MoveForward updates the car's movement and target when it reaches or overshoots its destination
void AICar::MoveForward(std::chrono::milliseconds time) {
    Car::MoveForward(time);
    double const newDist = distanceToTarget();

    // If arrived or passed the target
    if (newDist < 0.5 || newDist > prevDist) {
        // Update current position to target
        startCol = targetCol;
        startRow = targetRow;
        startPos = target;
        SetPosition(target.x, target.y, target.z);

        unsigned int const row = startRow;
        unsigned int const col = startCol;
        std::vector<target_option> options;

        // Determine new options from the current intersection
        // Same logic as constructor — look for valid neighboring road tiles

        // EAST
        if (row > 0 && map->IsRoad(col, row - 1) &&
            (!map->IsStraightRoad(col, row) || map->GetNode(col, row) == ROAD_EAST_WEST)) {
            target_option opt{EAST};
            unsigned int currRow = row - 1;
            while (currRow > 0 && map->IsStraightRoad(col, currRow)) currRow--;
            opt.target = map->GetNodePosition(col, currRow);
            opt.row = currRow;
            opt.col = col;
            options.push_back(opt);
        }

        // SOUTH
        if (col < map->GetWidth() - 1 && map->IsRoad(col + 1, row) &&
            (!map->IsStraightRoad(col, row) || map->GetNode(col, row) == ROAD_NORTH_SOUTH)) {
            target_option opt{SOUTH};
            unsigned int currCol = col + 1;
            while (currCol < map->GetWidth() - 1 && map->IsStraightRoad(currCol, row)) currCol++;
            opt.target = map->GetNodePosition(currCol, row);
            opt.row = row;
            opt.col = currCol;
            options.push_back(opt);
        }

        // WEST
        if (row < map->GetHeight() - 1 && map->IsRoad(col, row + 1) &&
            (!map->IsStraightRoad(col, row) || map->GetNode(col, row) == ROAD_EAST_WEST)) {
            target_option opt{WEST};
            unsigned int currRow = row + 1;
            while (currRow < map->GetHeight() - 1 && map->IsStraightRoad(col, currRow)) currRow++;
            opt.target = map->GetNodePosition(col, currRow);
            opt.row = currRow;
            opt.col = col;
            options.push_back(opt);
        }

        // NORTH
        if (col > 0 && map->IsRoad(col - 1, row) &&
            (!map->IsStraightRoad(col, row) || map->GetNode(col, row) == ROAD_NORTH_SOUTH)) {
            target_option opt{NORTH};
            unsigned int currCol = col - 1;
            while (currCol > 0 && map->IsStraightRoad(currCol, row)) currCol--;
            opt.target = map->GetNodePosition(currCol, row);
            opt.row = row;
            opt.col = currCol;
            options.push_back(opt);
        }

        // Avoid reversing unless there's no other option
        if (options.size() > 1) {
            rand_dir_options reverse;
            switch (currDirr) {
                case NORTH: reverse = SOUTH; break;
                case EAST:  reverse = WEST; break;
                case SOUTH: reverse = NORTH; break;
                case WEST:  reverse = EAST; break;
            }

            // Remove reverse option
            options.erase(std::remove_if(options.begin(), options.end(),
                [reverse](const target_option& x) { return x.dir == reverse; }),
                options.end());
        }

        // Choose new direction and update state
        unsigned int const chosenIndex = static_cast<unsigned int>((std::rand() / double(RAND_MAX)) * options.size());
        target_option target = options.at(chosenIndex);

        switch (target.dir) {
            case NORTH: SetRotation(3 * M_PI / 2); break;
            case EAST:  SetRotation(M_PI); break;
            case SOUTH: SetRotation(M_PI / 2); break;
            case WEST:  SetRotation(0); break;
        }

        currDirr = target.dir;
        this->target = target.target;
        prevDist = distanceToTarget();
        targetRow = target.row;
        targetCol = target.col;
    } else {
        // Still approaching target, just update distance
        prevDist = newDist;
    }
}

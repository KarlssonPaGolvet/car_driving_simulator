#pragma once  // Ensure the header is only included once during compilation

#include "Car.h"       // Base class that AICar inherits from
#include "Map.h"       // Provides map information
#include <vector>      
#include <cstdlib>     
#include <cmath>       

// Enum representing directions
enum rand_dir_options {
    NORTH,
    SOUTH,
    EAST,
    WEST
};

// Structure used to store target position
struct target_option {
    rand_dir_options dir;  // Direction
    vec3 target;           // Target position
    uint16_t row, col;     // Grid coordinates of target position
};

// AICar inherits from Car and adds autonomous movement logic 
class AICar : public Car {
private:
    Map* map;                  // Pointer to the map
    vec3 target;               // Current target position
    vec3 startPos;             // Starting position 
    unsigned int startRow;     // Grid row of start node
    unsigned int startCol;     // Grid column of start node
    unsigned int targetRow;    // Grid row of target node
    unsigned int targetCol;    // Grid column of target node
    rand_dir_options currDirr; // Current direction 
    double prevDist{0};        // Distance to target during previous frame

    // Selects a random starting road tile and returns its position
    vec3 GetRandomStartPos(Map* const map);

    // Computes distance from current position to the target position
    double distanceToTarget() const;

    // Generates a random RGB color
    vec3 randColor() const;

public:
    // Constructor that auto-generates a random color
    AICar(Model* const model, Map* const map, double speed, Shader const mainShader, Shader const shadowShader);

    // Constructor with explicit color input
    AICar(Model* const model, Map* const map, double speed, vec3 const color, Shader const mainShader, Shader const shadowShader);

    // Moves the car forward and updates target and direction upon reaching intersections
    void MoveForward(std::chrono::milliseconds time);
};

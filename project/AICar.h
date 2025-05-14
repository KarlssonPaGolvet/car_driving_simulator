#pragma once  // Ensure the header is only included once during compilation

#include "Car.h"       // Base class that AICar inherits from
#include "Map.h"       // Provides map/grid information
#include <vector>      // For using std::vector
#include <cstdlib>     // For std::rand()
#include <cmath>       // For std::sqrt and std::pow

// Enumeration representing possible directions the AI car can take
enum rand_dir_options {
    NORTH,
    SOUTH,
    EAST,
    WEST
};

// Structure used to store a possible target destination
struct target_option {
    rand_dir_options dir;  // Direction to move
    vec3 target;           // World position to move toward
    uint16_t row, col;     // Grid coordinates of the target
};

// AICar class inherits from Car and adds autonomous movement logic based on the road network
class AICar : public Car {
private:
    Map* map;                  // Pointer to the map
    vec3 target;               // Current target in world coordinates
    vec3 startPos;             // Starting position on the map
    unsigned int startRow;     // Grid row at current/previous node
    unsigned int startCol;     // Grid column at current/previous node
    unsigned int targetRow;    // Grid row of the current target
    unsigned int targetCol;    // Grid column of the current target
    rand_dir_options currDirr; // Current direction of movement
    double prevDist{0};        // Distance to target during the previous frame

    // Selects a random starting road tile and returns its world position
    vec3 GetRandomStartPos(Map* const map);

    // Computes Euclidean distance from current position to the target
    double distanceToTarget() const;

    // Generates a random RGB color (used for rendering this car)
    vec3 randColor() const;

public:
    // Constructor that auto-generates a random color
    AICar(Model* const model, Map* const map, double speed, Shader const mainShader, Shader const shadowShader);

    // Constructor with explicit color input
    AICar(Model* const model, Map* const map, double speed, vec3 const color, Shader const mainShader, Shader const shadowShader);

    // Moves the car forward and updates target and direction upon reaching intersections
    void MoveForward(std::chrono::milliseconds time);
};

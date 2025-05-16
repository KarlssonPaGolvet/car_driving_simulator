#pragma once    // Ensure the header is only included once during compilation

#include <vector>
#include "objects/CollisionObject.h"    // Defines what a CollisionObject is

// Struct defining a rectangular border area
struct CollisionBorder {
    float min_x, min_y;  // Minimum X and Y coordinates 
    float max_x, max_y;  // Maximum X and Y coordinates
};

// The CollisionHandler class manages collision detection between game objects
class CollisionHandler {
private:
    // List of static collision objects
    std::vector<CollisionObject const*> m_buildingCollisionObjects;

    // List of dynamic collision objects
    std::vector<CollisionObject const*> m_AICollisionObjects;

    // Border to restrict where objects can move
    CollisionBorder border;

public:
    // Adds a building collision object 
    void AddBuildingCollisionObject(CollisionObject const* object);

    // Adds an AI car collision object 
    void AddAICollisionObject(CollisionObject const* object);

    // Sets the border
    void AddBorder(float const min_x, float const min_y, float const max_x, float const max_y);

    // Checks if a given object collides with a building or the border
    bool CollidesWithBuilding(CollisionObject const* object, float const x, float const y);

    // Checks if a given object collides with an AI car or the border
    bool CollidesWithAI(CollisionObject const* object, float const x, float const y);

    // Returns the total number of collision objects
    size_t GetCollisionObjectCount() const;

    // Retrieves a specific collision object by index 
    CollisionObject const* GetCollisionObject(size_t const index) const;
};
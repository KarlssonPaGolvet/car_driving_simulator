#pragma once    // Ensure the header is only included once during compilation

#include <vector>
#include "objects/CollisionObject.h"    // Defines what a CollisionObject is

// Struct defining a rectangular border area for limiting object movement or collision bounds
struct CollisionBorder {
    float min_x, min_y;  // Minimum X and Y coordinates (bottom-left corner)
    float max_x, max_y;  // Maximum X and Y coordinates (top-right corner)
};

// The CollisionHandler class manages collision detection between game objects.
// It separates collision checks between buildings and AI-controlled entities.
class CollisionHandler {
private:
    // List of static collision objects, like buildings
    std::vector<CollisionObject const*> m_buildingCollisionObjects;

    // List of dynamic collision objects, like AI-controlled vehicles
    std::vector<CollisionObject const*> m_AICollisionObjects;

    // Optional border to restrict where objects can exist or move
    CollisionBorder border;

public:
    // Adds a static building object to the collision system
    void AddBuildingCollisionObject(CollisionObject const* object);

    // Adds a dynamic AI object to the collision system
    void AddAICollisionObject(CollisionObject const* object);

    // Sets the global movement/collision border
    void AddBorder(float const min_x, float const min_y, float const max_x, float const max_y);

    // Checks if a given object at (x, y) position collides with any building object
    bool CollidesWithBuilding(CollisionObject const* object, float const x, float const y);

    // Checks if a given object at (x, y) position collides with any AI object
    bool CollidesWithAI(CollisionObject const* object, float const x, float const y);

    // Returns the total number of all collision objects (buildings + AI)
    size_t GetCollisionObjectCount() const;

    // Retrieves a specific collision object by index (from combined list if implemented that way)
    CollisionObject const* GetCollisionObject(size_t const index) const;
};
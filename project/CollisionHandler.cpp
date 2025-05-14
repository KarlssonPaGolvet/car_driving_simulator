#include "CollisionHandler.h"

// Adds a building collision object 
void CollisionHandler::AddBuildingCollisionObject(CollisionObject const* object) {
    m_buildingCollisionObjects.emplace_back(object);
}

// Adds an AI collision object 
void CollisionHandler::AddAICollisionObject(CollisionObject const* object) {
    m_AICollisionObjects.emplace_back(object);
}

// Sets the border of the world or a zone
void CollisionHandler::AddBorder(float const min_x, float const min_y, float const max_x, float const max_y) {
    border.min_x = min_x;
    border.min_y = min_y;
    border.max_x = max_x;
    border.max_y = max_y;
}

// Checks if the given object would collide with any building or go outside the world border
bool CollisionHandler::CollidesWithBuilding(CollisionObject const* object, float const x, float const y) {
    // First, check if the object's position is out of bounds
    if (x < border.min_x || x > border.max_x || y < border.min_y || y > border.max_y) {
        return true;
    }

    // Then check collision with all registered building objects
    for (auto* otherObject : m_buildingCollisionObjects) {
        if (object->OtherCollides(otherObject)) {
            return true;
        }
    }

    return false; // No collisions detected
}

// Checks if the given object would collide with any AI-controlled object or border
bool CollisionHandler::CollidesWithAI(CollisionObject const* object, float const x, float const y) {
    // Border check
    if (x < border.min_x || x > border.max_x || y < border.min_y || y > border.max_y) {
        return true;
    }

    // Check against other AI objects
    for (auto* otherObject : m_AICollisionObjects) {
        if (object->OtherCollides(otherObject)) {
            return true;
        }
    }

    return false; // No collisions detected
}

// Returns total number of tracked collision objects
size_t CollisionHandler::GetCollisionObjectCount() const {
    return m_buildingCollisionObjects.size() + m_AICollisionObjects.size();
}

// Retrieves a collision object by index
CollisionObject const* CollisionHandler::GetCollisionObject(size_t const index) const {
    // If index is within building object list, return directly
    if (index < m_buildingCollisionObjects.size()) {
        return m_buildingCollisionObjects.at(index);
    }

    // Otherwise, wrap to AI list
    return m_AICollisionObjects.at(index % m_buildingCollisionObjects.size());
}

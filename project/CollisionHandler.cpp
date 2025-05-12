#include "CollisionHandler.h"

void CollisionHandler::AddBuildingCollisionObject(CollisionObject const* object){
    m_buildingCollisionObjects.emplace_back(object);
}

void CollisionHandler::AddAICollisionObject(CollisionObject const* object){
    m_AICollisionObjects.emplace_back(object);
}


void CollisionHandler::AddBorder(float const min_x, float const min_y, float const max_x, float const max_y){
    border.min_x = min_x;
    border.min_y = min_y;
    border.max_x = max_x;
    border.max_y = max_y;
}

bool CollisionHandler::CollidesWithBuilding(CollisionObject const* object, float const x, float const y) {
    if (x < border.min_x || x > border.max_x || y < border.min_y || y > border.max_y) {
        return true;
    }
    for (auto* otherObject : m_buildingCollisionObjects) {
        if (object->OtherCollides(otherObject)) {
            return true;
        } 
    }
    return false;
}


bool CollisionHandler::CollidesWithAI(CollisionObject const* object, float const x, float const y) {
    if (x < border.min_x || x > border.max_x || y < border.min_y || y > border.max_y) {
        return true;
    }
    for (auto* otherObject : m_AICollisionObjects) {
        if (object->OtherCollides(otherObject)) {
            return true;
        } 
    }
    return false;
}

size_t CollisionHandler::GetCollisionObjectCount() const{
    return m_buildingCollisionObjects.size() + m_AICollisionObjects.size();
}

CollisionObject const* CollisionHandler::GetCollisionObject(size_t const index) const{
    return index < m_buildingCollisionObjects.size() ? m_buildingCollisionObjects.at(index) : m_AICollisionObjects.at(index % m_buildingCollisionObjects.size());
}
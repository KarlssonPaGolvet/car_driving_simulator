#include "CollisionHandler.h"

void CollisionHandler::AddCollisionRectangle(float const upperLeft_x, float const upperLeft_y, float const lowerRight_x, float const lowerRight_y){
    CollisionRectangle rec;
    rec.upperLeft_x = upperLeft_x;
    rec.upperLeft_y = upperLeft_y;
    rec.lowerRight_x= lowerRight_x;
    rec.lowerRight_y = lowerRight_y;
    m_collisionObjects.emplace_back(rec);
}

void CollisionHandler::AddBorder(float const min_x, float const min_y, float const max_x, float const max_y){
    border.min_x = min_x;
    border.min_y = min_y;
    border.max_x = max_x;
    border.max_y = max_y;
}

bool CollisionHandler::Collides(float const x ,float const y) {
    if (x < border.min_x || x > border.max_x || y < border.min_y || y > border.max_y) {
        return true;
    }
    for (const auto& rec : m_collisionObjects) {
        if (x >= rec.upperLeft_x && x <= rec.lowerRight_x && y <= rec.upperLeft_y && y >= rec.lowerRight_y) {
            return true;
        } 
    }
    return false;
}


size_t CollisionHandler::GetCollisionObjectCount() const{
    return m_collisionObjects.size();
}

CollisionRectangle CollisionHandler::GetCollisionObject(size_t const index) const{
    return m_collisionObjects.at(index);
}
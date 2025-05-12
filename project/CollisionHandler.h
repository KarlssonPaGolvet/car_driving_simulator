#pragma once
#include <vector>
#include "objects/CollisionObject.h"


struct CollisionBorder
{
    float min_x, min_y, max_x, max_y;
};



class CollisionHandler
{
private:
    std::vector<CollisionObject const*> m_buildingCollisionObjects, m_AICollisionObjects;
    CollisionBorder border;
public:
    //CollisionHandler(/* args */);

    void AddBuildingCollisionObject(CollisionObject const* object);
    void AddAICollisionObject(CollisionObject const* object);
    void AddBorder(float const min_x, float const min_y, float const max_x, float const max_y);
    bool CollidesWithBuilding(CollisionObject const* object, float const x, float const y);
    bool CollidesWithAI(CollisionObject const* object, float const x, float const y);

    size_t GetCollisionObjectCount() const;
    CollisionObject const* GetCollisionObject(size_t const index) const;

    //~CollisionHandler();
};

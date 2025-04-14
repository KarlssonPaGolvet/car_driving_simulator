#include <vector>

struct CollisionRectangle
{
    float upperLeft_x, upperLeft_y, lowerRight_x, lowerRight_y;
};

struct CollisionBorder
{
    float min_x, min_y, max_x, max_y;
};



class CollisionHandler
{
private:
    std::vector<CollisionRectangle> m_collisionObjects;
    CollisionBorder border;
public:
    //CollisionHandler(/* args */);

    void AddCollisionRectangle(float const upperLeft_x, float const upperLeft_y, float const lowerRight_x, float const lowerRight_y);
    void AddBorder(float const min_x, float const min_y, float const max_x, float const max_y);
    bool Collides(float const x ,float const y);

    size_t GetCollisionObjectCount() const;
    CollisionRectangle GetCollisionObject(size_t const index) const;

    //~CollisionHandler();
};

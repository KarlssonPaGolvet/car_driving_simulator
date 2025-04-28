class CollisionShape{
public:
    virtual bool PointCollides(float const x, float const y) = 0;
    virtual bool LineIntersects(float const x1, float const y1, float const x2, float const y2) = 0;
};

class CollisionRectangle : private CollisionShape{
    float const upper_left_x;
    float const upper_left_y;
    float const lower_right_x;
    float const lower_right_y;
    
    CollisionRectangle(float const upper_left_x, float const upper_left_y, float const lower_right_x, float const lower_right_y) : 
        upper_left_x{upper_left_x}, upper_left_y{upper_left_y}, lower_right_x{lower_right_x}, lower_right_y{lower_right_y}  {}

    bool PointCollides(float const x, float const y) override{
        return x >= upper_left_x && x <= lower_right_x && y <= upper_left_y && y >= lower_right_y;
    };

};

class CollisionObject{
    CollisionShape* shape;

public:
    bool PointCollides(float const x, float const y){
        return shape->PointCollides(x, y);
    };
    bool LineIntersects(float const x1, float const y1, float const x2, float const y2){
        return shape->LineIntersects(x1, y1, x2, y2);
    } 
};
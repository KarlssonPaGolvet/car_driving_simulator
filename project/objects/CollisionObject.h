#pragma once
#include "../LittleOBJLoader.h"
#include <tuple>

// Gets the boundary coordinates under height_limit
static void AnalyzeModel(Model*const model,
    float*const min_x,
    float*const min_y,
    float*const max_x,
    float*const max_y,
    float const height_limit
){
    *min_x = INFINITY;
    *min_y = INFINITY;
    *max_x = 0;
    *max_y = 0;
    for (size_t i = 0; i < model->numVertices; i++)
    {
        vec3 const& vert = model->vertexArray[i];
        if (vert.y < height_limit){
            *max_x = std::max(vert.x, *max_x);
            *max_y = std::max(vert.z, *max_y);
            *min_x = std::min(vert.x, *min_x);
            *min_y = std::min(vert.z, *min_y);
        }
    }

    if (*min_x == INFINITY){
        *min_x = *min_y = *max_x = *max_y = 0; // If no valid verts
        printf("No valid verts in model\n");
    }    
    
}
class CollisionShape{
public:
    // virtual void Move(float const dx, float const dy){
    //     printf("You should not see this \n");
    // }
    // virtual void Rotate(float const dr){
    //     return;
    // };
    virtual bool PointCollides(float const x, float const y){
        return false;
    }
    virtual bool LineIntersects(float const x1, float const y1, float const x2, float const y2){
        return false;
    }
};




// Sources: 
// https://stackoverflow.com/questions/62028169/how-to-detect-when-rotated-rectangles-are-colliding-each-other
// https://github.com/ArthurGerbelot/rect-collide/blob/master/src/index.js
class CollisionRectangle : public CollisionShape{
    
    vec2 center;
    vec2 size;
    // Radians
    float angle;
    
    CollisionRectangle(float const center_x, float const center_y, float const size_x, float const size_y, float angle) : 
        center{center_x, center_y}, size{size_x, size_y}, angle{angle}  {}

    

    struct Line {
        vec2 origin, direction;
        Line(float const x, float const y, float const dx, float const dy)
        : origin{x, y}, direction{dx, dy}
        {}
    };

    vec2 Rotate(vec2 const org, float const theta){
        return vec2(
            org.x * cos(theta) - org.y * sin(theta),
            org.x * sin(theta) - org.y * cos(theta)
        );
    }
    
    std::tuple<Line, Line> getAxis(CollisionRectangle*const rect){
        vec2 const OX = vec2(1, 0);
        vec2 const OY = vec2(0, 1);

        vec2 const RX = Rotate(OX, rect->angle);
        vec2 const RY = Rotate(OY, rect->angle);

        return {
            Line(rect->center.x, rect->center.y, RX.x, RX.y),
            Line(rect->center.x, rect->center.y, RY.x, RY.y)
        };
    }

    vec2 Multiply(vec2 const org, vec2 const factor){
        return vec2(org.x * factor.x, org.y * factor.y);
    }

    vec2 Multiply(vec2 const org, float const factor){
        return vec2(org.x * factor, org.y * factor);
    }

    vec2 Add(vec2 const org, vec2 const factor){
        return vec2(org.x + factor.x, org.y + factor.y);
    }

    std::tuple<vec2, vec2, vec2, vec2> getCorners(CollisionRectangle*const rect){
        std::tuple<Line, Line> const axis = getAxis(rect);
        vec2 const RX = Multiply(std::get<0>(axis).direction, rect->size.x / 2);
        vec2 const RY = Multiply(std::get<1>(axis).direction, rect->size.y / 2);
        return {
            Add(Add(rect->center, RX), RY),
            Add(Add(rect->center, RX), Multiply(RY, -1)),
            Add(Add(rect->center, Multiply(RX, -1)), Multiply(RY, -1)),
            Add(Add(rect->center, Multiply(RX, -1)), RY)
        };
    }

    vec2 Project(vec2 const vec, Line const line){
        float const dotProduct = line.direction.x * (vec.x - line.origin.x)
            + line.direction.y * (vec.y - line.origin.y);
        return {
            line.origin.x + line.direction.x * dotProduct,
            line.origin.y + line.direction.y * dotProduct
        };
    }

    // TODO: rename
    struct Futher{
        float signedDistance;
        vec2 corner;
        vec2 projected;
        bool init = false;
    };

    vec2 Minus(vec2 const vec, vec2 const otherVec){
        return {vec.x - otherVec.x, vec.y - otherVec.y};
    }

    float Magnitude(vec2 const vec){
        return std::sqrt(vec.x * vec.x + vec.y * vec.y);
    }

    // TODO: name
    void func2(Line const line, uint const dimension, 
        vec2 const& corner, 
        CollisionRectangle const * const rect,
        std::tuple<Futher, Futher> * const futhers    
    ){
        
        vec2 const projected = Project(corner, line);
        vec2 const cornerProjected = Minus(projected, rect->center);

        bool const sign = (cornerProjected.x * line.direction.x) + (cornerProjected.y * line.direction.y) > 0;
        float const signedDistance = Magnitude(cornerProjected) * (sign ? 1 : -1);
        
        Futher futher_min = std::get<0>(*futhers);
        Futher futher_max = std::get<1>(*futhers);
        if (!futher_min.init || futher_min.signedDistance > signedDistance){
            std::get<0>(*futhers).corner = corner;
            std::get<0>(*futhers).signedDistance = signedDistance;
            std::get<0>(*futhers).projected = projected;
            std::get<0>(*futhers).init = true;
        }
        
        if (!futher_max.init || futher_max.signedDistance < signedDistance){
            std::get<1>(*futhers).corner = corner;
            std::get<1>(*futhers).signedDistance = signedDistance;
            std::get<1>(*futhers).projected = projected;
            std::get<1>(*futhers).init = true;
        }

    }

    // TODO: name
    void func(Line const line, uint const dimension, 
        std::tuple<vec2, vec2, vec2, vec2>const& corners, bool* collision, 
        CollisionRectangle const * const rect){
        // 0->min, 1->max
        std::tuple<Futher, Futher> futhers{Futher(), Futher()};
        // What??
        float const rectHalfSize = (dimension == 0 ? rect->size.x : rect->size.y) / 2;
        func2(line, dimension, std::get<0>(corners), rect, &futhers);
        func2(line, dimension, std::get<1>(corners), rect, &futhers);
        func2(line, dimension, std::get<2>(corners), rect, &futhers);
        func2(line, dimension, std::get<3>(corners), rect, &futhers);

        if (!((std::get<0>(futhers).signedDistance < 0 && std::get<1>(futhers).signedDistance > 0)
        || abs(std::get<0>(futhers).signedDistance) < rectHalfSize
        || abs(std::get<1>(futhers).signedDistance) < rectHalfSize))
        {
            *collision = false;
        }
        

    }

    bool ProjectionCollides(CollisionRectangle*const rect, CollisionRectangle*const onRect){
        std::tuple<Line, Line> const lines = getAxis(onRect);
        std::tuple<vec2, vec2, vec2, vec2> const corners = getCorners(rect);
        bool collision = true;
        //printf("Checking Collision\n");
        func(std::get<0>(lines), 0, corners, &collision, onRect);
        func(std::get<1>(lines), 1, corners, &collision, onRect);
        if (collision) printf("Collision between {%.2f, %.2f} {%.2f, %.2f} and {%.2f, %.2f} {%.2f, %.2f}\n", 
            rect->center.x, rect->center.y, rect->size.x, rect->size.y,
            onRect->center.x, onRect->center.y, onRect->size.x, onRect->size.y    
        );
        return collision;
    }

public:

    void setCenter(vec2 const newCenter){
        center = newCenter;
    }

    vec2 getCenter() const{
        return center;
    }

    void setSize(vec2 const newSize){
        size = newSize;
    }

    void setAngle(float const newAngle){
        angle = newAngle;
    }

    void MoveCollision(float const dx, float const dy){
        center.x += dx; center.y += dy;
        //printf("Moved collision {%.2f, %.2f}, {%.2f, %.2f}, %.2f\n", center.x, center.y, size.x, size.y, angle);
    }

    void RotateCollision(float const dr){
        angle += dr;
        if (angle > 2*M_PI) angle -= 2*M_PI;
        if (angle < -2*M_PI) angle += 2*M_PI;
        ///printf("Rotated to %.2f\n", angle);
    }


    bool RectIntersects(CollisionRectangle*const otherRect) {
        return ProjectionCollides(this, otherRect) && ProjectionCollides(otherRect, this);
    };
    
};
static CollisionShape* CreateCollisionShape(Model*const model, vec3 const offset, vec3 const scaling) {
    CollisionRectangle* const rect = (CollisionRectangle*) malloc(sizeof(CollisionRectangle));
    float min_x, min_y, max_x, max_y;
    AnalyzeModel(model, &min_x, &min_y, &max_x, &max_y, 0.2 - offset.y);
    rect->setCenter({((max_x + min_x) / 2) + offset.x, ((max_x + min_y) / 2) + offset.z});
    rect->setSize({(max_x - min_x) * scaling.x, (max_y - min_y) * scaling.z});
    rect->setAngle(0);
    printf("Created Collision Shape {%f, %f} {%f, %f}\n", min_x, min_y, max_x - min_x, max_y - min_y);
    return reinterpret_cast<CollisionShape*>(rect);
}

static CollisionShape* CreateCollisionShape(Model*const model) {
    return CreateCollisionShape(model, {0, 0, 0}, {1, 1, 1});
}


class CollisionObject{
    CollisionShape* shape;

public:
    [[deprecated("Only use this if you will use another constructor before object use")]]
    CollisionObject() : shape{NULL} {};

    CollisionObject(CollisionShape*const collisionShape) : shape{collisionShape}{};

    void MoveCollision(float const dx, float const dy){
        //if (dynamic_cast<CollisionRectangle*>(shape)) 
            ((CollisionRectangle*)shape)->MoveCollision(dx, dy);
    }

    void RotateCollision(float const dr){
        ((CollisionRectangle*)shape)->RotateCollision(dr);
    }

    bool PointCollides(float const x, float const y){
        return shape->PointCollides(x, y);
    };
    bool LineIntersects(float const x1, float const y1, float const x2, float const y2){
        return shape->LineIntersects(x1, y1, x2, y2);
    } 

    bool OtherCollides(CollisionObject const*const other) const {
        return reinterpret_cast<CollisionRectangle*>(shape)->RectIntersects(reinterpret_cast<CollisionRectangle*>(other->shape));
        //return false;
    }

    vec2 GetCenter() const {
        return ((CollisionRectangle*)shape)->getCenter();
    }

    // ~CollisionObject(){
    //     delete shape;
    // }
};
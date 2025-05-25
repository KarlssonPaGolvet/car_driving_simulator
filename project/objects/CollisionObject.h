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



// Sources: 
// https://stackoverflow.com/questions/62028169/how-to-detect-when-rotated-rectangles-are-colliding-each-other
// https://github.com/ArthurGerbelot/rect-collide/blob/master/src/index.js
class CollisionRectangle{
    
    // The coordinate for the center of the rectangle
    vec2 center;

    // The size of the rectangle
    vec2 size;
    
    // Radians
    float angle;
    
    // Constructor
    CollisionRectangle(float const center_x, float const center_y, float const size_x, float const size_y, float angle) : 
        center{center_x, center_y}, size{size_x, size_y}, angle{angle}  {}

    // Gets a tuple of Lines that represent the rectangles rotated x and y axis
    std::tuple<Line, Line> getAxis() const;

    // Gets a tuple of vec2 that represent the coordinates for the rotated rectangles four corners
    std::tuple<vec2, vec2, vec2, vec2> getCorners() const;

    

    // Represent a distance result from a corner projection
    struct Distance{
        float signedDistance;
        vec2 corner;
        vec2 projected;
        bool init = false;
    };

    // Represent maximium and minimum distances from corner projections
    struct Limits{
        Distance minimum, maximum;
    };

    // Projects corner onto axis of rect and updates limits if new limit
    void GetCornerProjectionLimits(Line const axis, uint const dimension, 
        vec2 const& corner, 
        CollisionRectangle const * const rect,
        Limits * const limits) const;

    // Project corners onto the axis and checks if it intersects with rect 
    void ProjectRectCornersOntoAxis(Line const axis, uint const dimension, 
        std::tuple<vec2, vec2, vec2, vec2>const& corners, bool* collision, 
        CollisionRectangle const * const rect) const;

    // Check if rect projected onto onRect collides
    bool ProjectionCollides(CollisionRectangle*const rect, CollisionRectangle*const onRect) const;

public:
    // Sets new center point of rectangle
    void setCenter(vec2 const newCenter){
        center = newCenter;
    }

    // Gets center point of rectangle
    vec2 getCenter() const{
        return center;
    }

    // Sets new rectangle size
    void setSize(vec2 const newSize){
        size = newSize;
    }

    // Sets new rectangle angle
    void setAngle(float const newAngle){
        angle = newAngle;
    }

    // Moves collision center to {x + dx, y + dy}
    void MoveCollision(float const dx, float const dy){
        center.x += dx; center.y += dy;
    }

    // Rotates collision dr radians clockwise
    void RotateCollision(float const dr){
        angle += dr;
        if (angle > 2*M_PI) angle -= 2*M_PI;
        if (angle < -2*M_PI) angle += 2*M_PI;
    }

    // Checks if this intersects (i.e. collides) with otherRect
    bool RectIntersects(CollisionRectangle*const otherRect) {
        // Projects both onto eachother and checks that both resulted in a collision
        return ProjectionCollides(this, otherRect) && ProjectionCollides(otherRect, this);
    };
    
};

// Creates a Collision Rectangle based on the models vertices and provided offset, scaling and roation
static CollisionRectangle* CreateCollisionShape(Model*const model, vec3 const offset, vec3 const scaling, float const rot){
    CollisionRectangle* const rect = (CollisionRectangle*) malloc(sizeof(CollisionRectangle));
    float const rotation = -rot;
    
    // Get the axis maximums and minimums of the models vertices
    float min_x, min_y, max_x, max_y;
    AnalyzeModel(model, &min_x, &min_y, &max_x, &max_y, 0.2 - offset.y);
    
    // Set center with scaling, offset and rotation applied
    float const center_x = ((max_x + min_x) * scaling.x / 2) + offset.x;
    float const center_y = ((max_x + min_y) * scaling.y / 2) + offset.z;
    rect->setCenter({center_x * cos(rotation) - center_y * sin(rotation), center_x * sin(rotation) + center_y * cos(rotation)});
    
    // Since we only do rotations in multiples of 90 degrees, we get two cases for the x-size and y-size
    rotation == M_PI / 2 || rotation == 3*M_PI/2 ? 
    rect->setSize({(max_y - min_y) * scaling.z, (max_x - min_x) * scaling.x})
    : rect->setSize({(max_x - min_x) * scaling.x, (max_y - min_y) * scaling.z});
    
    // Set angle and return resulting collsion rectangle
    rect->setAngle(rotation);
    return rect;
}

// Wrapper for standard models without initial offset, scaling and rotation
static CollisionRectangle* CreateCollisionShape(Model*const model)
{
    return CreateCollisionShape(model, {0, 0, 0}, {1, 1, 1}, 0);
}

// An object that can collide or be collided with
class CollisionObject{
    // Shape representing the collidable area
    CollisionRectangle* shape;

public:
    [[deprecated("Only use this if you will use another constructor before object use")]]
    CollisionObject() : shape{NULL} {};

    CollisionObject(CollisionRectangle*const collisionShape) : shape{collisionShape}{};

    // Moves the collision shape to {x + dx, y + dy}
    void MoveCollision(float const dx, float const dy){
        shape->MoveCollision(dx, dy);
    }

    // Rotates collision shape by dr
    void RotateCollision(float const dr){
        shape->RotateCollision(dr);
    }

    // Checks if this collides with given collision object
    bool OtherCollides(CollisionObject const*const other) const {
        return shape->RectIntersects(other->shape);
    }

    // Gets the center of the collision shape
    vec2 GetCenter() const {
        return shape->getCenter();
    }

};
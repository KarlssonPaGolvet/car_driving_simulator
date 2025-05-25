#include "CollisionObject.h"

std::tuple<Line, Line> CollisionRectangle::getAxis() const {
    vec2 const OX = vec2(1, 0);
    vec2 const OY = vec2(0, 1);

    vec2 const RX = Rotate(OX, this->angle);
    vec2 const RY = Rotate(OY, this->angle);

    return {
        Line(this->center.x, this->center.y, RX.x, RX.y),
        Line(this->center.x, this->center.y, RY.x, RY.y)
    };
}

std::tuple<vec2, vec2, vec2, vec2> CollisionRectangle::getCorners() const {
    std::tuple<Line, Line> const axis = getAxis();
    vec2 const RX = Multiply(std::get<0>(axis).direction, this->size.x / 2);
    vec2 const RY = Multiply(std::get<1>(axis).direction, this->size.y / 2);
    return {
        Add(Add(this->center, RX), RY),
        Add(Add(this->center, RX), Multiply(RY, -1)),
        Add(Add(this->center, Multiply(RX, -1)), Multiply(RY, -1)),
        Add(Add(this->center, Multiply(RX, -1)), RY)
    };
}

void CollisionRectangle::GetCornerProjectionLimits(Line const axis, uint const dimension, 
        vec2 const& corner, 
        CollisionRectangle const * const rect,
        Limits * const limits) const
{
    // Result of projecting corner onto line
        vec2 const projected = Project(corner, axis);
        // Vector from center of rect to the projected result
        vec2 const cornerProjected = Minus(projected, rect->center);

        bool const sign = (cornerProjected.x * axis.direction.x) + (cornerProjected.y * axis.direction.y) > 0;
        float const signedDistance = Magnitude(cornerProjected) * (sign ? 1 : -1);
        
        // If new minimum
        if (!limits->minimum.init || limits->minimum.signedDistance > signedDistance){
            limits->minimum.corner = corner;
            limits->minimum.signedDistance = signedDistance;
            limits->minimum.projected = projected;
            limits->minimum.init = true;
        }
        
        // If new maximum
        if (!limits->maximum.init || limits->maximum.signedDistance < signedDistance){
            limits->maximum.corner = corner;
            limits->maximum.signedDistance = signedDistance;
            limits->maximum.projected = projected;
            limits->maximum.init = true;
        }

}

void CollisionRectangle::ProjectRectCornersOntoAxis(Line const axis, uint const dimension, 
        std::tuple<vec2, vec2, vec2, vec2>const& corners, bool* collision, 
        CollisionRectangle const * const rect) const
{
        
        // Limits of projection distance results
        Limits limits{Distance(), Distance()};
        
        float const rectHalfSize = (dimension == 0 ? rect->size.x : rect->size.y) / 2;
        
        // Project all corners onto axis and record the maximum and minimum distances from rect center
    GetCornerProjectionLimits(axis, dimension, std::get<0>(corners), rect, &limits);
    GetCornerProjectionLimits(axis, dimension, std::get<1>(corners), rect, &limits);
    GetCornerProjectionLimits(axis, dimension, std::get<2>(corners), rect, &limits);
    GetCornerProjectionLimits(axis, dimension, std::get<3>(corners), rect, &limits);

    // No collision if all of the folllowing applies:
    // - minimum and maximum are on the same side of center
    // - absolute distance of minimum is outside of rect
    // - aboslute distance of maximum is outised of rect
    if (!((limits.minimum.signedDistance < 0 && limits.maximum.signedDistance > 0)
    || abs(limits.minimum.signedDistance) < rectHalfSize
    || abs(limits.maximum.signedDistance) < rectHalfSize))
    {
        *collision = false;
    }
}

bool CollisionRectangle::ProjectionCollides(CollisionRectangle*const rect, CollisionRectangle*const onRect) const
{
    std::tuple<Line, Line> const axis = onRect->getAxis();
    std::tuple<vec2, vec2, vec2, vec2> const corners = rect->getCorners();
    // Assume collision
    bool collision = true;

    // Check if rect projected onto onRect axis 0 (x-axis) collides
    ProjectRectCornersOntoAxis(std::get<0>(axis), 0, corners, &collision, onRect);
    
    // Check if rect projected onto onRect axis 1 (y-axis) collides
    ProjectRectCornersOntoAxis(std::get<1>(axis), 1, corners, &collision, onRect);
    return collision;
}


#pragma once    // Ensure the header is only included once during compilation

#include "RenderObject.h"     // Provides rendering capabilities
#include "CollisionObject.h"  // Provides collision detection capabilities

// The Building class represents a static world object that can be both rendered and used for collision detection
class Building : public RenderObject, public CollisionObject {

public:
    // Constructor
    Building(Model* const model, mat4 const mtvMatrix, vec2 position,
             Shader const shader, Shader const shadowShader,
             Texture const texture, vec3 const offset, vec3 const scaling, float const rotation)
        : RenderObject(model, mtvMatrix, shader, shadowShader, texture),
          CollisionObject(CreateCollisionShape(model, offset, scaling, rotation))  // Initialize collision shape
    {
        MoveCollision(position.x, position.y);  // Position the collision shape in the world
    }
};
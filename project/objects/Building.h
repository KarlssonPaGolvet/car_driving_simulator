#pragma once    // Ensure the header is only included once during compilation

#include "RenderObject.h"     // Provides rendering capabilities
#include "CollisionObject.h"  // Provides collision detection capabilities

// The Building class represents a static world object that can be both rendered and used for collision detection.
// It inherits from both RenderObject and CollisionObject.
class Building : public RenderObject, public CollisionObject {

public:
    // Constructor:
    // - model: pointer to the 3D model used for rendering
    // - mtvMatrix: model-to-view matrix
    // - position: 2D position on the map
    // - shader: shader used for regular rendering
    // - shadowShader: shader used for rendering shadows
    // - texture: texture applied to the model
    // - offset, scaling, rotation: transformation parameters for the collision shape
    Building(Model* const model, mat4 const mtvMatrix, vec2 position,
             Shader const shader, Shader const shadowShader,
             Texture const texture, vec3 const offset, vec3 const scaling, float const rotation)
        : RenderObject(model, mtvMatrix, shader, shadowShader, texture),
          CollisionObject(CreateCollisionShape(model, offset, scaling, rotation))  // Initialize collision shape
    {
        MoveCollision(position.x, position.y);  // Position the collision shape in the world
    }
};
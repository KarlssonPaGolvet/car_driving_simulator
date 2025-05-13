#pragma once
#include "RenderObject.h"
#include "CollisionObject.h"

class Building : public RenderObject, public CollisionObject {
    
public:
    Building(Model*const model, mat4 const mtvMatrix, vec2 position,
            Shader const shader, Shader const shadowShader,
            Texture const texture, vec3 const offset, vec3 const scaling, float const rotation) : RenderObject(model, mtvMatrix, shader, shadowShader, texture),
                CollisionObject(CreateCollisionShape(model, offset, scaling, rotation)){
                    MoveCollision(position.x, position.y);
                }

};
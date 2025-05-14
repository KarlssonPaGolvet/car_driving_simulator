#pragma once    // Ensure the header is only included once during compilation

#include "RenderObject.h"  // Base class for drawable 3D objects

// GroundTile represents a single tile of ground in the scene.
class GroundTile : public RenderObject {
    // Inherit constructors from RenderObject
    using RenderObject::RenderObject;
};
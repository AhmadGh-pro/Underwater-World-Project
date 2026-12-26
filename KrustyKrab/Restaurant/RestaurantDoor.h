#pragma once

// =====================================================
// Reusable fully-textured arched door.
// The supplied bitmap contains the complete visible design,
// including the metal frame, so no separate frame geometry
// is added by this class.
// =====================================================

namespace RestaurantDoorShape
{
    // Same profile is used to cut the matching opening in the rear wall.
    const float ARCH_POWER = 0.69f;
}

class RestaurantDoor
{
public:
    enum Facing
    {
        FACE_POS_Z,
        FACE_NEG_Z,
        FACE_POS_X,
        FACE_NEG_X
    };

    // width: complete outside width of the textured door.
    // straightHeight + archHeight: complete height of the door.
    // depth: physical thickness of the door slab.
    // doorTexture: ID returned by LoadTexture(); use -1 for plain fallback.
    // edgeColor: color of the narrow exposed side faces.
    void Draw(
        float centerX,
        float baseY,
        float centerZ,
        float width,
        float straightHeight,
        float archHeight,
        float depth,
        Facing facing,
        int doorTexture,
        const float edgeColor[3]
    ) const;
};

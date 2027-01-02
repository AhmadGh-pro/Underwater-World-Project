#pragma once

#include <vector>
#include "RestaurantDoors.h"

// =====================================================
// Keeps the camera out of walls, furniture, characters
// and closed doors. All shapes are in restaurant
// coordinates. The player is a thin capsule: feet below
// the camera, head just above it.
// =====================================================
class RestaurantCollision
{
public:
    // true = collision works, false = walk through things.
    bool enabled;

    RestaurantCollision();

    // Fixes the new position (x, y, z) after a move that
    // started at (oldX, oldY, oldZ).
    void Resolve(float oldX, float oldY, float oldZ,
                 float& x, float& y, float& z,
                 const RestaurantDoors& doors) const;

private:
    struct Box
    {
        float x1, x2, y1, y2, z1, z2;
        int door;       // -1 = always solid, else the door name
    };
    struct Circle { float x, z, radius, y1, y2; };

    std::vector<Box> boxes;
    std::vector<Circle> circles;

    void AddBox(float x1, float x2, float y1, float y2,
                float z1, float z2, int door = -1);
    void AddCircle(float x, float z, float radius,
                   float y1, float y2);

    // True if the move from "old" enters something solid.
    bool Blocked(float oldX, float oldY, float oldZ,
                 float x, float y, float z,
                 const RestaurantDoors& doors) const;
};

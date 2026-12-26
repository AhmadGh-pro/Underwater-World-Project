#pragma once

// =====================================================
// Shared texture IDs used by all restaurant components.
// Textures are loaded once by KrustyKrab::Initialize().
// =====================================================
struct RestaurantTextures
{
    int roofWood;
    int greenFloor;
    int woodPillars;
    int door;                 // Complete rear kitchen door texture.
    int metalWall;             // Metal partition walls around the rear rooms.

    RestaurantTextures()
    {
        roofWood = -1;
        greenFloor = -1;
        woodPillars = -1;
        door = -1;
        metalWall = -1;
    }
};

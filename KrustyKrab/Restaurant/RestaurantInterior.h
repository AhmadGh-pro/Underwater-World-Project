#pragma once

#include "RestaurantTextures.h"

// =====================================================
// Interior-only geometry: green plank floor and two supports.
// =====================================================
class RestaurantInterior
{
public:
    void DrawFloor(const RestaurantTextures& textures);
    void DrawSupportColumns(const RestaurantTextures& textures);
};

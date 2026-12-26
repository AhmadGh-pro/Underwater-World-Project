#pragma once

#include "RestaurantTextures.h"

// =====================================================
// External supporting structure: foundation and two arches.
// =====================================================
class RestaurantStructure
{
public:
    void DrawFoundation(const RestaurantTextures& textures);
    void DrawSideArches(const RestaurantTextures& textures);
};

#pragma once

#include "RestaurantTextures.h"
#include "RestaurantDoor.h"

// =====================================================
// Restaurant enclosure: front glass, side glass, rear wall,
// and the centered metal kitchen/service door.
// =====================================================
class RestaurantFacade
{
public:
    void DrawFront(const RestaurantTextures& textures, float doorAngle);
    void DrawSides();
    void DrawBack(const RestaurantTextures& textures, float doorAngle);

private:
    // Reusable arched door component for the rear kitchen/service entrance.
    RestaurantDoor kitchenDoor;
};

#pragma once

#include "RestaurantTextures.h"
#include "RestaurantDoors.h"

// =====================================================
// Rear rooms and metal enclosure:
// - Mr. Krabs' office on the left (-X)
// - Kitchen in the middle
// - Restroom on the right (+X)
// - Arched doorways from dining hall to all three rooms
// - Centered food pass-through opening opposite main entrance
// - Additional arched opening between kitchen and office
// - Closed street-facing metal wall along the restroom side
// =====================================================
class RestaurantBackRooms
{
public:
    void Draw(const RestaurantTextures& textures, const RestaurantDoors& doors);

private:
    void DrawRoomDividerWalls(int metalTexture);
    void DrawDiningPartition(int metalTexture);
    void DrawFoodPassThroughShelf(int metalTexture);
};

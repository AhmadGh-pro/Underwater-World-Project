#pragma once

#include "Restaurant/RestaurantTextures.h"
#include "Restaurant/RestaurantStructure.h"
#include "Restaurant/RestaurantRoof.h"
#include "Restaurant/RestaurantFacade.h"
#include "Restaurant/RestaurantInterior.h"
#include "Restaurant/RestaurantBackRooms.h"
#include "Restaurant/RestaurantCashier.h"
#include "Restaurant/RestaurantFurniture.h"
#include "Restaurant/RestaurantCashierArea.h"
#include "Restaurant/RestaurantDoors.h"
#include "Restaurant/RestaurantRestroom.h"
#include "Restaurant/RestaurantOffice.h"
#include "Restaurant/RestaurantKitchen.h"
#include "Restaurant/RestaurantLamps.h"
#include "Restaurant/RestaurantFish.h"
#include "Restaurant/RestaurantSound.h"
#include "Restaurant/KrustyKrabLayout.h"
// =====================================================
// Main restaurant controller.
// It loads shared textures and delegates drawing to components.
// =====================================================
class KrustyKrab
{
public:
    KrustyKrab();

    // Call once after the OpenGL context has been created.
    bool Initialize();

    // Draw the complete restaurant at its world position.
    void Draw();
	// openDoors
	void Update(float deltaTime) { doors.Update(deltaTime); fish.Update(deltaTime); }

    // Camera position in world coordinates.
    void UpdateSound(float x, float y, float z, float deltaTime)
    {
        sound.Update(x - KrustyKrabLayout::WORLD_CENTER_X, y,
                     z - KrustyKrabLayout::WORLD_CENTER_Z, deltaTime);
    }
void ToggleDoorNear(float x, float z, float viewX, float viewZ)
{
    doors.ToggleNear(x, z, viewX, viewZ);
}
	

private:
    // Shared texture IDs - loaded only once.
    RestaurantTextures textures;

    // Separate responsibilities.
    RestaurantStructure structure;
    RestaurantRoof roof;
    RestaurantFacade facade;
    RestaurantInterior interior;
    RestaurantBackRooms backRooms;
    RestaurantCashier cashier;
	RestaurantFurniture furniture;
	RestaurantCashierArea cashierArea;
	RestaurantDoors doors;
	RestaurantRestroom restroom;
	RestaurantOffice office;
	RestaurantKitchen kitchen;
	RestaurantFish fish;
	RestaurantSound sound;
	RestaurantLamps lamps;
	void DrawInterior();
	
};

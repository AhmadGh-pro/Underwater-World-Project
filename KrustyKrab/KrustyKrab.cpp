#include "KrustyKrab.h"

#include <windows.h>
#include <gl.h>
#include <glu.h>

#include "texture.h"
#include "Restaurant/KrustyKrabLayout.h"

// =====================================================
// Constructor
// =====================================================
KrustyKrab::KrustyKrab()
{
    // Texture IDs are initialized to -1 by RestaurantTextures.
}

// =====================================================
// Texture initialization
// Must run once after OpenGL has a valid rendering context.
// =====================================================
bool KrustyKrab::Initialize()
{
    textures.roofWood = LoadTexture(
        (char*)"Textures\\restorant body\\roofWood.bmp"
    );

    textures.greenFloor = LoadTexture(
        (char*)"Textures\\restorant body\\greenFloor.bmp"
    );

    textures.woodPillars = LoadTexture(
        (char*)"Textures\\restorant body\\woodpilars.bmp"
    );

    // Reusable kitchen/service door texture.
    textures.door = LoadTexture(
        (char*)"Textures\\restorant body\\door.bmp"
    );

    textures.metalWall = LoadTexture(
        (char*)"Textures\\restorant body\\metalwall.bmp"
    );
	cashierArea.Initialize();

    return textures.roofWood >= 0 &&
           textures.greenFloor >= 0 &&
           textures.woodPillars >= 0 &&
           textures.door >= 0 &&
           textures.metalWall >= 0;
}

// =====================================================
// Main drawing sequence
// Opaque structure is drawn first; transparent glass is last.
// =====================================================
void KrustyKrab::Draw()
{
    glPushMatrix();

    // Keep the restaurant centered on the circular plaza.
    glTranslatef(
        KrustyKrabLayout::WORLD_CENTER_X,
        0.0f,
        KrustyKrabLayout::WORLD_CENTER_Z
    );

    // 1. Foundation and green interior floor.
    structure.DrawFoundation(textures);
    interior.DrawFloor(textures);

    // 2. External supporting arches and the barrel roof.
    structure.DrawSideArches(textures);
    roof.Draw(textures);

    // 3. Rear wooden wall and slightly +X-shifted, lowered metal service door.
    facade.DrawBack(textures, doors.Angle(RestaurantDoors::BACK));

    // 4. Rear room block: office, kitchen, restroom, arched portals and centered service hatch.
    backRooms.Draw(textures, doors);

    // 5. Interior supports (one left, one right).
    interior.DrawSupportColumns(textures);

    // 6. Rowboat-shaped cashier counter, aligned with the food hatch.
    cashier.Draw();
	cashierArea.Draw(textures);

	// 7.tables
	furniture.Draw();

	// 8.restRoom
	restroom.Draw(textures, doors.Angle(RestaurantDoors::STALL));

if (restroom.BeginMirror())
{
    interior.DrawFloor(textures);
    roof.Draw(textures);
    facade.DrawBack(textures, doors.Angle(RestaurantDoors::BACK));
    backRooms.Draw(textures, doors);
    restroom.Draw(textures, doors.Angle(RestaurantDoors::STALL));
    restroom.EndMirror();
}

    // 9.ront and side glass are drawn after opaque geometry.
    facade.DrawFront(textures, doors.Angle(RestaurantDoors::MAIN));
    facade.DrawSides();

    glPopMatrix();
}

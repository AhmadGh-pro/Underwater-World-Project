#include "KrustyKrab.h"

#include <windows.h>
#include <gl.h>
#include <glu.h>

#include "texture.h"
#include "Restaurant/KrustyKrabLayout.h"

// Which room is being redrawn for the night lamps (-1 = normal draw).
static int lightRoom = -1;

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
    office.Initialize();
    kitchen.Initialize();
    fish.Initialize();
    sound.Initialize();

    return textures.roofWood >= 0 &&
           textures.greenFloor >= 0 &&
           textures.woodPillars >= 0 &&
           textures.door >= 0 &&
           textures.metalWall >= 0;
}

// =====================================================
// Opaque interior. Parts that never move are stored in
// display lists, so they are built once only.
// =====================================================
void KrustyKrab::DrawInterior()
{
    static GLuint shellList = 0, hallList = 0, kitchenList = 0;

    const bool all = (lightRoom < 0);
    const bool hall = all || lightRoom == RestaurantLamps::HALL;
    const bool kitchenRoom = all || lightRoom == RestaurantLamps::KITCHEN;
    const bool restRoom = all || lightRoom == RestaurantLamps::RESTROOM;

    // 1. Foundation, floor, arches, roof and supports.
    if (!glIsList(shellList))
    {
        shellList = glGenLists(1);
        glNewList(shellList, GL_COMPILE);
        structure.DrawFoundation(textures);
        interior.DrawFloor(textures);
        structure.DrawSideArches(textures);
        roof.Draw(textures);
        interior.DrawSupportColumns(textures);
        glEndList();
    }
    glCallList(shellList);

    // 2. Rear wall, back rooms and their doors (they move).
    if (kitchenRoom || restRoom)
        facade.DrawBack(textures, doors.Angle(RestaurantDoors::BACK));
    backRooms.Draw(textures, doors);

    // 3. Dining hall.
    if (hall)
    {
        if (!glIsList(hallList))
        {
            hallList = glGenLists(1);
            glNewList(hallList, GL_COMPILE);
            cashier.Draw();
            furniture.Draw();
            glEndList();
        }
        glCallList(hallList);
        cashierArea.Draw(textures);
        fish.DrawCustomers();
    }

    // 4. Kitchen.
    if (kitchenRoom)
    {
        if (!glIsList(kitchenList))
        {
            kitchenList = glGenLists(1);
            glNewList(kitchenList, GL_COMPILE);
            kitchen.Draw();
            glEndList();
        }
        glCallList(kitchenList);
        kitchen.DrawChef();
    }

    // 5. Restroom.
    if (restRoom)
        restroom.Draw(textures, doors.Angle(RestaurantDoors::STALL));

    // 6. Office (it has its own lamp pass).
    if (all)
        office.Draw();
}

// =====================================================
// Main drawing sequence
// Opaque structure is drawn first; transparent glass is last.
// =====================================================
void KrustyKrab::Draw()
{
    glPushMatrix();

    // Keep the restaurant centered on the circular plaza.
    // Everything below must stay between Push and Pop.
    glTranslatef(
        KrustyKrabLayout::WORLD_CENTER_X,
        0.0f,
        KrustyKrabLayout::WORLD_CENTER_Z
    );

    DrawInterior();
    lamps.Draw();

    // Reflection in the restroom mirror.
    if (restroom.BeginMirror())
    {
        interior.DrawFloor(textures);
        roof.Draw(textures);
        facade.DrawBack(textures, doors.Angle(RestaurantDoors::BACK));
        backRooms.Draw(textures, doors);
        restroom.Draw(textures, doors.Angle(RestaurantDoors::STALL));
        lamps.Draw();
        restroom.EndMirror();
    }

    // Night: add the light of the lamps, room by room.
    for (int room = 0; room < RestaurantLamps::ROOMS; room++)
    {
        if (lamps.BeginRoomLight(room))
        {
            lightRoom = room;
            DrawInterior();
            lightRoom = -1;
            lamps.EndRoomLight();
        }
    }
    office.DrawLampLight();
    lamps.DrawOutsideGlow();

    // Glass is last, and drawn once only.
    facade.DrawFront(textures, doors.Angle(RestaurantDoors::MAIN));
    facade.DrawSides();

    glPopMatrix();

    // Outside the Push/Pop: the street uses world coordinates.
    fish.DrawStreet();
}

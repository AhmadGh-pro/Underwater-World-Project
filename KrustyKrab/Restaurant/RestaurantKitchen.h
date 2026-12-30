#pragma once

#include "StaticModel.h"

// =====================================================
// Kitchen: stove and fryer under a hood, a cupboard,
// a sauce table, plate shelves, barrels and a chest.
// =====================================================
class RestaurantKitchen
{
public:
    // Loads SpongeBob; call once after OpenGL is ready.
    bool Initialize();

    void Draw() const;

    // Kept apart from Draw(): the model builds its own display
    // list, which is not allowed inside another one.
    void DrawChef() const;

private:
    void DrawStove() const;
    void DrawFryer() const;
    void DrawHood() const;
    void DrawCupboard() const;
    void DrawSauceTable() const;
    void DrawShelves() const;
    void DrawBarrel(float x, float z) const;
    void DrawChest() const;

    StaticModel chef;      // SpongeBob holding his spatula
};

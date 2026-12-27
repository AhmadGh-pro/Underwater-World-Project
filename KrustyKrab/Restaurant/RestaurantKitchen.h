#pragma once

// =====================================================
// Kitchen: stove and fryer under a hood, a cupboard,
// a sauce table, plate shelves, barrels and a chest.
// =====================================================
class RestaurantKitchen
{
public:
    void Draw() const;

private:
    void DrawStove() const;
    void DrawFryer() const;
    void DrawHood() const;
    void DrawCupboard() const;
    void DrawSauceTable() const;
    void DrawShelves() const;
    void DrawBarrel(float x, float z) const;
    void DrawChest() const;
};

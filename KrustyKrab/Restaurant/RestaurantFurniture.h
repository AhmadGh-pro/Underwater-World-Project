#pragma once

// =====================================================
// Dining hall furniture:
// ship-wheel tables with barrel stools.
// Three sets on the left (-X) and three on the right (+X).
// =====================================================
class RestaurantFurniture
{
public:
    void Draw() const;

private:
    // One table with its barrel stools around it.
    void DrawSet(float x, float z, const float angles[], int stoolCount) const;

    // Vertical tube; different radii make a cone shape.
    static void Band(float y1, float r1, float y2, float r2,
                     float red, float green, float blue, bool staves = false);

    // Flat circle facing up.
    static void Disc(float y, float radius, float r, float g, float b);

    // Horizontal wheel handle pointing outward, built from tubes.
    static void Handle(float angleDegrees);

    void DrawTable() const;

    // Wooden barrel stool with two metal hoops.
    void DrawBarrel(float x, float z) const;
};

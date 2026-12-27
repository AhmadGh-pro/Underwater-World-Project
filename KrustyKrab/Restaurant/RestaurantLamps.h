#pragma once

#include <windows.h>
#include <gl.h>

// =====================================================
// Hanging lanterns: 8 in the dining hall, 2 in the
// kitchen and 1 in the restroom. They light up at night
// only. (The office has its own lamp.)
// =====================================================
class RestaurantLamps
{
public:
    enum { HALL, KITCHEN, RESTROOM, ROOMS };

    // The lanterns themselves.
    void Draw() const;

    // Night only: returns true when this room must be drawn
    // again to receive the light of its lamps.
    bool BeginRoomLight(int room) const;
    void EndRoomLight() const;

    // Night only: warm light leaving through the glass.
    void DrawOutsideGlow() const;

private:
    void DrawLantern(float x, float z, bool night) const;
    bool IsNight() const;
};

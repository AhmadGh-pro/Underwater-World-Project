#pragma once

#include "StaticModel.h"

// =====================================================
// The fish customers:
//   - the big fish waiting in front of the cashier,
//   - fish sitting on some of the barrel stools,
//   - three fish walking and a boat driving on the street.
// =====================================================
class RestaurantFish
{
public:
    RestaurantFish();

    // Loads the models; call once after OpenGL is ready.
    bool Initialize();

    // Moves the walking fish.
    void Update(float deltaTime);

    // Restaurant coordinates.
    void DrawCustomers() const;

    // World coordinates (the street).
    void DrawStreet() const;

private:
    enum { CHOCOLATE, BOAT, MORTY, BASS, SEATED_KINDS };
    enum { WALKERS = 3, FRAMES = 12 };

    StaticModel bigFish;
    StaticModel seated[SEATED_KINDS];
    StaticModel walking[WALKERS][FRAMES];

    StaticModel boat;    // drives the other way
    StaticModel propeller;
    StaticModel driver;  // arms reaching for the wheel

    // Boat with its driver, spinning propeller and bubbles.
    void DrawBoat(float x) const;
    void DrawBoatBubbles(float x) const;

    float time;    // seconds since the start
};

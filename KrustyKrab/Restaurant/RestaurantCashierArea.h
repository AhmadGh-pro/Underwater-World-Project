#pragma once

#include "StaticModel.h"
#include "RestaurantTextures.h"

// =====================================================
// Everything around the cashier boat: Squidward, the cash
// register, the hanging sign and the window frame.
// =====================================================
class RestaurantCashierArea
{
public:
    RestaurantCashierArea() : signTexture(0) {}

    void Initialize();
    void Draw(const RestaurantTextures& textures) const;

private:
    void DrawWindowFrame(int doorTexture) const;
    void DrawRegisterShelf(int woodTexture) const;
    void DrawHangingSign() const;

    StaticModel squidward;
    StaticModel cashRegister;
    int signTexture;
};

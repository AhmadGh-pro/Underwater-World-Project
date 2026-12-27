#pragma once

#include <windows.h>
#include <gl.h>

#include "StaticModel.h"

// =====================================================
// Manager office: desk, captain chair, two barrel chairs,
// the safe wheel on the back wall and a hanging lamp
// that lights the room at night.
// =====================================================
class RestaurantOffice
{
public:
    void Initialize();
    void Draw() const;

    // Night only. Call after the whole interior is drawn
    // and before the glass.
    void DrawLampLight() const;

private:
    void DrawFurniture() const;
    void DrawBarrelChair(float x, float z) const;
    void DrawSafeWheel() const;
    void DrawLamp(bool night) const;
    void DrawRoomSurfaces() const;
    void DrawWindowGlow() const;
    bool IsNight() const;
    void DrawManager() const;

    StaticModel manager;
};

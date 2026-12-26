#pragma once

#include <windows.h>
#include <gl.h>

#include "RestaurantTextures.h"

// =====================================================
// Restroom: toilet stall with swinging wooden doors, a
// sink, a life-ring curtain and a reflecting mirror.
// =====================================================
class RestaurantRestroom
{
public:
    void Draw(const RestaurantTextures& textures, float stallAngle) const;

    // Mirror: call BeginMirror(), then draw the room again,
    // then EndMirror(). Returns false when nothing to reflect.
    bool BeginMirror() const;
    void EndMirror() const;

private:
    void DrawSink() const;
    void DrawMirrorFrame() const;
    void DrawCurtain() const;
    void DrawStall(int woodTexture, float angle) const;
    void DrawToilet() const;
};

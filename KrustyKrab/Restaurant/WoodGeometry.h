#pragma once

// =====================================================
// Shared OpenGL geometry helpers for wooden and solid parts.
// =====================================================
namespace WoodGeometry
{
    void ApplyWetWoodMaterial();

    void DrawSolidBox(
        float x1, float y1, float z1,
        float x2, float y2, float z2,
        float red, float green, float blue);

    void DrawTexturedWoodBox(
        float x1, float y1, float z1,
        float x2, float y2, float z2,
        int textureID,
        float red, float green, float blue,
        float textureScale);

    void DrawTexturedPillarBox(
        float x1, float y1, float z1,
        float x2, float y2, float z2,
        int textureID,
        float textureScale);
}

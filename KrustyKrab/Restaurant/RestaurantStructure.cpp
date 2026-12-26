#include <windows.h>
#include <gl.h>
#include <cmath>

#include "RestaurantStructure.h"
#include "KrustyKrabLayout.h"
#include "WoodGeometry.h"

static const float STRUCTURE_PI = 3.14159265f;

// =====================================================
// Draw one thick side arch along the restaurant depth.
// The texture U coordinate follows the curved arc length,
// so the wood pattern follows the shape instead of stretching.
// =====================================================
static void DrawTexturedSideArch(
    float x1, float x2,
    float halfDepth,
    float baseY,
    float springY,
    float archHeight,
    float thickness,
    int textureID)
{
    if (textureID < 0)
        return;

    const int segments = 64;
    const float textureScale = 0.50f;

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT);

    // Front and rear vertical legs follow the shifted roof center.
    const float centerZ = KrustyKrabLayout::SIDE_ARCH_CENTER_Z;

    WoodGeometry::DrawTexturedPillarBox(
        x1, baseY, centerZ - halfDepth,
        x2, springY, centerZ - halfDepth + thickness,
        textureID, textureScale
    );

    WoodGeometry::DrawTexturedPillarBox(
        x1, baseY, centerZ + halfDepth - thickness,
        x2, springY, centerZ + halfDepth,
        textureID, textureScale
    );

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    WoodGeometry::ApplyWetWoodMaterial();
    glColor3f(1.0f, 1.0f, 1.0f);

    const float innerRadius = halfDepth - thickness;
    const float innerHeight = archHeight - thickness;

    for (int i = 0; i < segments; ++i)
    {
        float a1 = (float)i * STRUCTURE_PI / segments;
        float a2 = (float)(i + 1) * STRUCTURE_PI / segments;

        // Outer curve.
        float oz1 = centerZ - halfDepth * cosf(a1);
        float oy1 = springY + archHeight * sinf(a1);
        float oz2 = centerZ - halfDepth * cosf(a2);
        float oy2 = springY + archHeight * sinf(a2);

        // Inner curve follows the same shifted Z center.
        float iz1 = centerZ - innerRadius * cosf(a1);
        float iy1 = springY + innerHeight * sinf(a1);
        float iz2 = centerZ - innerRadius * cosf(a2);
        float iy2 = springY + innerHeight * sinf(a2);

        // Normals on the outer elliptical curve.
        float ny1 = sinf(a1) / archHeight;
        float nz1 = -cosf(a1) / halfDepth;
        float n1 = sqrtf(ny1 * ny1 + nz1 * nz1);
        ny1 /= n1;
        nz1 /= n1;

        float ny2 = sinf(a2) / archHeight;
        float nz2 = -cosf(a2) / halfDepth;
        float n2 = sqrtf(ny2 * ny2 + nz2 * nz2);
        ny2 /= n2;
        nz2 /= n2;

        // For woodpilars.bmp, V follows the beam's arc length (grain direction),
        // while U crosses the narrow beam width. This keeps the grain flowing
        // along the curve instead of rotating across it.
        float uWidth = (x2 - x1) * textureScale;
        float v1 = a1 * halfDepth * textureScale;
        float v2 = a2 * halfDepth * textureScale;
        float uThickness = thickness * textureScale;

        glBegin(GL_QUADS);

        // Outer curved surface: grain follows the curve from front to back.
        glNormal3f(0.0f, ny1, nz1);
        glTexCoord2f(0.0f, v1);       glVertex3f(x1, oy1, oz1);
        glNormal3f(0.0f, ny2, nz2);
        glTexCoord2f(0.0f, v2);       glVertex3f(x1, oy2, oz2);
        glTexCoord2f(uWidth, v2);     glVertex3f(x2, oy2, oz2);
        glTexCoord2f(uWidth, v1);     glVertex3f(x2, oy1, oz1);

        // Inner curved surface: same direction and scale as the outer surface.
        glNormal3f(0.0f, -ny1, -nz1);
        glTexCoord2f(uWidth, v1);     glVertex3f(x2, iy1, iz1);
        glNormal3f(0.0f, -ny2, -nz2);
        glTexCoord2f(uWidth, v2);     glVertex3f(x2, iy2, iz2);
        glTexCoord2f(0.0f, v2);       glVertex3f(x1, iy2, iz2);
        glTexCoord2f(0.0f, v1);       glVertex3f(x1, iy1, iz1);

        // Left thickness face.
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glTexCoord2f(0.0f, v1);                 glVertex3f(x1, oy1, oz1);
        glTexCoord2f(uThickness, v1);           glVertex3f(x1, iy1, iz1);
        glTexCoord2f(uThickness, v2);           glVertex3f(x1, iy2, iz2);
        glTexCoord2f(0.0f, v2);                 glVertex3f(x1, oy2, oz2);

        // Right thickness face.
        glNormal3f(1.0f, 0.0f, 0.0f);
        glTexCoord2f(0.0f, v2);                 glVertex3f(x2, oy2, oz2);
        glTexCoord2f(uThickness, v2);           glVertex3f(x2, iy2, iz2);
        glTexCoord2f(uThickness, v1);           glVertex3f(x2, iy1, iz1);
        glTexCoord2f(0.0f, v1);                 glVertex3f(x2, oy1, oz1);

        glEnd();
    }

    glPopAttrib();
}

// =====================================================
// Foundation beams. The rear service-door opening is shifted slightly +X.
// The front entrance and rear service-door gaps remain clear.
// =====================================================
void RestaurantStructure::DrawFoundation(const RestaurantTextures& textures)
{
    const float outerX = KrustyKrabLayout::OUTER_HALF_WIDTH;
    const float innerX = KrustyKrabLayout::INNER_HALF_WIDTH;
    const float outerBackZ = KrustyKrabLayout::OUTER_BACK_Z;
    const float innerBackZ = KrustyKrabLayout::INNER_BACK_Z;
    const float innerFrontZ = KrustyKrabLayout::INNER_FRONT_Z;
    const float outerFrontZ = KrustyKrabLayout::OUTER_FRONT_Z;
    const float height = KrustyKrabLayout::FOUNDATION_HEIGHT;
    const float frontDoorHalf = KrustyKrabLayout::FRONT_DOOR_HALF_WIDTH;
    const float backDoorHalf = KrustyKrabLayout::BACK_DOOR_HALF_WIDTH;
    const float backDoorCenterX = KrustyKrabLayout::BACK_DOOR_CENTER_X;

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);

    // Right and left side beams.
    WoodGeometry::DrawTexturedPillarBox(
        innerX, 0.0f, outerBackZ, outerX, height, outerFrontZ,
        textures.woodPillars, 0.50f);

    WoodGeometry::DrawTexturedPillarBox(
        -outerX, 0.0f, outerBackZ, -innerX, height, outerFrontZ,
        textures.woodPillars, 0.50f);

    // Front beam split around the main glass entrance (+Z).
    WoodGeometry::DrawTexturedPillarBox(
        -innerX, 0.0f, innerFrontZ, -frontDoorHalf, height, outerFrontZ,
        textures.woodPillars, 0.50f);

    WoodGeometry::DrawTexturedPillarBox(
        frontDoorHalf, 0.0f, innerFrontZ, innerX, height, outerFrontZ,
        textures.woodPillars, 0.50f);

    // Rear beam split around the centered kitchen/service door (-Z).
    WoodGeometry::DrawTexturedPillarBox(
        -innerX, 0.0f, outerBackZ, backDoorCenterX - backDoorHalf, height, innerBackZ,
        textures.woodPillars, 0.50f);

    WoodGeometry::DrawTexturedPillarBox(
        backDoorCenterX + backDoorHalf, 0.0f, outerBackZ, innerX, height, innerBackZ,
        textures.woodPillars, 0.50f);

    glPopAttrib();
}

// =====================================================
// Two external side arches, left and right.
// =====================================================
void RestaurantStructure::DrawSideArches(const RestaurantTextures& textures)
{
    DrawTexturedSideArch(
        KrustyKrabLayout::SIDE_ARCH_LEFT_X1,
        KrustyKrabLayout::SIDE_ARCH_LEFT_X2,
        KrustyKrabLayout::SIDE_ARCH_HALF_DEPTH,
        KrustyKrabLayout::FOUNDATION_HEIGHT,
        KrustyKrabLayout::SIDE_ARCH_SPRING_Y,
        KrustyKrabLayout::SIDE_ARCH_HEIGHT,
        KrustyKrabLayout::SIDE_ARCH_THICKNESS,
        textures.woodPillars
    );

    DrawTexturedSideArch(
        KrustyKrabLayout::SIDE_ARCH_RIGHT_X1,
        KrustyKrabLayout::SIDE_ARCH_RIGHT_X2,
        KrustyKrabLayout::SIDE_ARCH_HALF_DEPTH,
        KrustyKrabLayout::FOUNDATION_HEIGHT,
        KrustyKrabLayout::SIDE_ARCH_SPRING_Y,
        KrustyKrabLayout::SIDE_ARCH_HEIGHT,
        KrustyKrabLayout::SIDE_ARCH_THICKNESS,
        textures.woodPillars
    );
}

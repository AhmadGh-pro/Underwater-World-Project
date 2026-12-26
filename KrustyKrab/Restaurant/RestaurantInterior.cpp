#include <windows.h>
#include <gl.h>

#include "RestaurantInterior.h"
#include "KrustyKrabLayout.h"
#include "WoodGeometry.h"
#include "LitSurface.h"

// =====================================================
// Green wooden floor. Its depth reaches the front glass-door
// plane and the inner face of the centered rear doorway.
// =====================================================
void RestaurantInterior::DrawFloor(const RestaurantTextures& textures)
{
    if (textures.greenFloor < 0)
        return;

    const float x1 = KrustyKrabLayout::FLOOR_LEFT_X;
    const float x2 = KrustyKrabLayout::FLOOR_RIGHT_X;
    const float z1 = KrustyKrabLayout::FLOOR_BACK_Z;
    const float z2 = KrustyKrabLayout::FLOOR_FRONT_Z;
    const float floorY = KrustyKrabLayout::FLOOR_Y;

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT | GL_DEPTH_BUFFER_BIT);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textures.greenFloor);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glColor3f(1.0f, 1.0f, 1.0f);

    glNormal3f(0.0f, 1.0f, 0.0f);

    // Keep the approved floor texture mapping and repeat count.
    const float p0[5] = { x1, floorY, z1, 0.0f, 0.0f };
    const float p1[5] = { x1, floorY, z2, 0.0f, 3.0f };
    const float p2[5] = { x2, floorY, z2, 4.0f, 3.0f };
    const float p3[5] = { x2, floorY, z1, 4.0f, 0.0f };

    // Many small quads so that lamps light the floor correctly.
    DrawLitSurface(p0, p1, p2, p3, 48, 36);

    glPopAttrib();
}

// =====================================================
// Two matching internal support columns, one on the left
// and one on the right, facing each other across the room.
// =====================================================
void RestaurantInterior::DrawSupportColumns(const RestaurantTextures& textures)
{
    const float halfWidth = KrustyKrabLayout::INTERIOR_POST_HALF_WIDTH;
    const float halfDepth = KrustyKrabLayout::INTERIOR_POST_HALF_DEPTH;
    const float centerX = KrustyKrabLayout::INTERIOR_POST_CENTER_X;
    const float centerZ = KrustyKrabLayout::INTERIOR_POST_CENTER_Z;
    const float bottomY = KrustyKrabLayout::INTERIOR_POST_BOTTOM_Y;
    const float topY = KrustyKrabLayout::INTERIOR_POST_TOP_Y;

    // Left support column.
    WoodGeometry::DrawTexturedPillarBox(
        -centerX - halfWidth, bottomY, centerZ - halfDepth,
        -centerX + halfWidth, topY, centerZ + halfDepth,
        textures.woodPillars, 0.50f
    );

    // Right support column.
    WoodGeometry::DrawTexturedPillarBox(
        centerX - halfWidth, bottomY, centerZ - halfDepth,
        centerX + halfWidth, topY, centerZ + halfDepth,
        textures.woodPillars, 0.50f
    );
}

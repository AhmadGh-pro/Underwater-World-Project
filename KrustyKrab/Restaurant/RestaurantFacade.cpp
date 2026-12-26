#include <windows.h>
#include <gl.h>
#include <cmath>

#include "RestaurantFacade.h"
#include "RestaurantDoor.h"
#include "KrustyKrabLayout.h"
#include "WoodGeometry.h"

// =====================================================
// Simple front glass quad. The facade uses alpha blending.
// =====================================================
static void DrawFrontGlassPanel(
    float x1, float x2,
    float y1, float y2,
    float z)
{
    glColor4f(0.55f, 0.85f, 0.95f, 0.30f);

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(x1, y1, z);
    glVertex3f(x2, y1, z);
    glVertex3f(x2, y2, z);
    glVertex3f(x1, y2, z);
    glEnd();
}

// =====================================================
// Rectangular glass panes on the left and right sides.
// The wood-filled semicircular part above them is untouched.
// =====================================================
static void DrawSideGlassPanel(
    float x,
    float zStart,
    float zEnd,
    bool rightSide)
{
    const float baseY = KrustyKrabLayout::FRONT_BASE_Y;
    const float topY = KrustyKrabLayout::FRONT_TOP_Y;

    glBegin(GL_QUADS);

    if (rightSide)
    {
        glNormal3f(1.0f, 0.0f, 0.0f);
        glVertex3f(x, baseY, zEnd);
        glVertex3f(x, baseY, zStart);
        glVertex3f(x, topY, zStart);
        glVertex3f(x, topY, zEnd);
    }
    else
    {
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glVertex3f(x, baseY, zStart);
        glVertex3f(x, baseY, zEnd);
        glVertex3f(x, topY, zEnd);
        glVertex3f(x, topY, zStart);
    }

    glEnd();
}

// =====================================================
// One glass door leaf with its golden handle.
// width is negative for the leaf that extends toward -X.
// =====================================================
static void DrawDoorLeaf(
    float hingeX,
    float width,
    float height,
    float z,
    float angle)
{
    const float handleX1 = width * 0.655f;
    const float handleX2 = width * 0.780f;
    const float left = (handleX1 < handleX2) ? handleX1 : handleX2;
    const float right = (handleX1 < handleX2) ? handleX2 : handleX1;

    glPushMatrix();
    glTranslatef(hingeX, 0.0f, z);
    glRotatef(angle, 0.0f, 1.0f, 0.0f);

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
    glNormal3f(0.0f, 0.0f, 1.0f);

    // Golden handle.
    glColor3f(0.95f, 0.65f, 0.12f);
    glBegin(GL_QUADS);
    glVertex3f(left, 1.15f, 0.04f);
    glVertex3f(right, 1.15f, 0.04f);
    glVertex3f(right, 1.75f, 0.04f);
    glVertex3f(left, 1.75f, 0.04f);
    glEnd();

    // Glass, drawn after the handle so it blends over it.
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    DrawFrontGlassPanel(
        (width > 0.0f) ? 0.0f : width,
        (width > 0.0f) ? width : 0.0f,
        0.0f, height, 0.0f);

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glPopMatrix();
}

// =====================================================
// Front facade: two fixed glass panels and a double glass
// entrance. The door has only its U-shaped wooden frame.
// =====================================================
void RestaurantFacade::DrawFront(
    const RestaurantTextures& textures, float doorAngle)
{
    const float leftSide = KrustyKrabLayout::FRONT_GLASS_LEFT;
    const float rightSide = KrustyKrabLayout::FRONT_GLASS_RIGHT;
    const float baseY = KrustyKrabLayout::FRONT_BASE_Y;
    const float topY = KrustyKrabLayout::FRONT_TOP_Y;
    const float glassZ = KrustyKrabLayout::FRONT_GLASS_Z;
    const float doorLeft = -KrustyKrabLayout::FRONT_DOOR_HALF_WIDTH;
    const float doorRight = KrustyKrabLayout::FRONT_DOOR_HALF_WIDTH;
    const float doorHeight = KrustyKrabLayout::FRONT_DOOR_HEIGHT;

    glPushAttrib(
        GL_ENABLE_BIT | GL_CURRENT_BIT | GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT
    );

    // The glass follows the world light too.
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    // Fixed glass panels on both sides of the entrance.
    DrawFrontGlassPanel(leftSide, doorLeft, baseY, topY, glassZ);
    DrawFrontGlassPanel(doorRight, rightSide, baseY, topY, glassZ);

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);

    // U-shaped wooden frame: two side posts and one top beam.
    const float frameZ1 = glassZ - 0.08f;
    const float frameZ2 = glassZ + 0.04f;

    WoodGeometry::DrawTexturedPillarBox(
        -1.35f, 0.0f, frameZ1,
        -1.20f, topY, frameZ2,
        textures.woodPillars, 0.50f
    );

    WoodGeometry::DrawTexturedPillarBox(
        1.20f, 0.0f, frameZ1,
        1.35f, topY, frameZ2,
        textures.woodPillars, 0.50f
    );

    WoodGeometry::DrawTexturedPillarBox(
        -1.35f, doorHeight, frameZ1,
         1.35f, topY, frameZ2,
        textures.woodPillars, 0.50f
    );

    // The two leaves swing inward around their outer edges.
    DrawDoorLeaf(-1.20f, 1.19f, doorHeight, glassZ, doorAngle);
    DrawDoorLeaf( 1.20f, -1.19f, doorHeight, glassZ, -doorAngle);

    glPopAttrib();
}

// =====================================================
// Side glass: rectangular panels only. The semicircular
// wooden end caps of the roof remain closed and unchanged.
// =====================================================
void RestaurantFacade::DrawSides()
{
    glPushAttrib(
        GL_ENABLE_BIT | GL_CURRENT_BIT | GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT
    );

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glColor4f(0.55f, 0.85f, 0.95f, 0.30f);

    // The +X restroom side is metal-closed behind the room partition.
    // Its glass therefore begins at the dining-hall partition only.
    DrawSideGlassPanel(
        7.79f,
        KrustyKrabLayout::ROOM_PARTITION_FRONT_Z,
        KrustyKrabLayout::ROOF_FRONT_Z,
        true
    );

    // The -X side remains glazed along its full length.
    DrawSideGlassPanel(
        -7.79f,
        KrustyKrabLayout::ROOF_BACK_Z,
        KrustyKrabLayout::ROOF_FRONT_Z,
        false
    );

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glPopAttrib();
}

// =====================================================
// Rear wall: roofWood texture with an arched opening that
// exactly follows the full-image textured metal door.
// =====================================================
void RestaurantFacade::DrawBack(
    const RestaurantTextures& textures, float doorAngle)
{
    const float wallLeft = KrustyKrabLayout::BACK_WALL_LEFT;
    const float wallRight = KrustyKrabLayout::BACK_WALL_RIGHT;
    const float backZ1 = KrustyKrabLayout::BACK_WALL_OUTER_Z;
    const float backZ2 = KrustyKrabLayout::BACK_WALL_INNER_Z;
    const float baseY = KrustyKrabLayout::BACK_WALL_BASE_Y;
    const float topY = KrustyKrabLayout::BACK_WALL_TOP_Y;

    // The whole door bitmap (including its metal border) fits this opening.
    const float doorCenterX = KrustyKrabLayout::BACK_DOOR_CENTER_X;
    const float doorHalfWidth = KrustyKrabLayout::BACK_DOOR_HALF_WIDTH;
    const float doorBottomY = KrustyKrabLayout::BACK_DOOR_BOTTOM_Y;
    const float straightHeight = KrustyKrabLayout::BACK_DOOR_STRAIGHT_HEIGHT;
    const float archHeight = KrustyKrabLayout::BACK_DOOR_ARCH_HEIGHT;
    const float springY = doorBottomY + straightHeight;

    const int segments = 64;
    const float woodScale = 0.35f;

    glPushAttrib(
        GL_ENABLE_BIT |
        GL_CURRENT_BIT |
        GL_TEXTURE_BIT |
        GL_LIGHTING_BIT
    );

    // =================================================
    // 1. Rear wooden wall: left and right rectangular parts
    // =================================================
    WoodGeometry::DrawTexturedWoodBox(
        wallLeft, baseY, backZ1,
        doorCenterX - doorHalfWidth, topY, backZ2,
        textures.roofWood, 0.62f, 0.42f, 0.28f, woodScale
    );

    WoodGeometry::DrawTexturedWoodBox(
        doorCenterX + doorHalfWidth, baseY, backZ1,
        wallRight, topY, backZ2,
        textures.roofWood, 0.62f, 0.42f, 0.28f, woodScale
    );

    // =================================================
    // 2. Upper wooden infill.
    // Its lower boundary follows the exact arched profile
    // of RestaurantDoor; this is part of the wall itself,
    // not an extra frame or a separate patch over the door.
    // =================================================
    if (textures.roofWood >= 0)
    {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, textures.roofWood);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        WoodGeometry::ApplyWetWoodMaterial();
        glColor3f(0.62f, 0.42f, 0.28f);

        for (int i = 0; i < segments; ++i)
        {
            float a1 = (float)i * 3.14159265f / (float)segments;
            float a2 = (float)(i + 1) * 3.14159265f / (float)segments;

            float x1 = doorCenterX + doorHalfWidth * cosf(a1);
            float x2 = doorCenterX + doorHalfWidth * cosf(a2);

            float sin1 = sinf(a1);
            float sin2 = sinf(a2);
            if (sin1 < 0.0f) sin1 = 0.0f;
            if (sin2 < 0.0f) sin2 = 0.0f;

            float y1 = springY + archHeight *
                powf(sin1, RestaurantDoorShape::ARCH_POWER);

            float y2 = springY + archHeight *
                powf(sin2, RestaurantDoorShape::ARCH_POWER);

            // Outer rear-wall face (-Z).
            glBegin(GL_QUADS);
            glNormal3f(0.0f, 0.0f, -1.0f);

            glTexCoord2f(x1 * woodScale, y1 * woodScale);
            glVertex3f(x1, y1, backZ1);

            glTexCoord2f(x2 * woodScale, y2 * woodScale);
            glVertex3f(x2, y2, backZ1);

            glTexCoord2f(x2 * woodScale, topY * woodScale);
            glVertex3f(x2, topY, backZ1);

            glTexCoord2f(x1 * woodScale, topY * woodScale);
            glVertex3f(x1, topY, backZ1);
            glEnd();

            // Inner restaurant-facing wall surface (+Z).
            glBegin(GL_QUADS);
            glNormal3f(0.0f, 0.0f, 1.0f);

            glTexCoord2f(x1 * woodScale, topY * woodScale);
            glVertex3f(x1, topY, backZ2);

            glTexCoord2f(x2 * woodScale, topY * woodScale);
            glVertex3f(x2, topY, backZ2);

            glTexCoord2f(x2 * woodScale, y2 * woodScale);
            glVertex3f(x2, y2, backZ2);

            glTexCoord2f(x1 * woodScale, y1 * woodScale);
            glVertex3f(x1, y1, backZ2);
            glEnd();

            // Close the wall thickness along the curved opening.
            glBegin(GL_QUADS);
            glNormal3f(0.0f, -1.0f, 0.0f);

            glTexCoord2f(0.0f, 0.0f);
            glVertex3f(x1, y1, backZ1);

            glTexCoord2f(0.0f, 1.0f);
            glVertex3f(x1, y1, backZ2);

            glTexCoord2f(1.0f, 1.0f);
            glVertex3f(x2, y2, backZ2);

            glTexCoord2f(1.0f, 0.0f);
            glVertex3f(x2, y2, backZ1);
            glEnd();
        }

        // Close the narrow horizontal top thickness of the rear wall.
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);

        glTexCoord2f((doorCenterX - doorHalfWidth) * woodScale, backZ1 * woodScale);
        glVertex3f(doorCenterX - doorHalfWidth, topY, backZ1);

        glTexCoord2f((doorCenterX - doorHalfWidth) * woodScale, backZ2 * woodScale);
        glVertex3f(doorCenterX - doorHalfWidth, topY, backZ2);

        glTexCoord2f((doorCenterX + doorHalfWidth) * woodScale, backZ2 * woodScale);
        glVertex3f(doorCenterX + doorHalfWidth, topY, backZ2);

        glTexCoord2f((doorCenterX + doorHalfWidth) * woodScale, backZ1 * woodScale);
        glVertex3f(doorCenterX + doorHalfWidth, topY, backZ1);
        glEnd();
    }

    // =================================================
    // 3. Complete reusable metal door.
    // door.bmp already contains the outer metal frame,
    // inner panel and nautical wheel, so no separate frame
    // is drawn around the image.
    // =================================================
    const float doorEdgeColor[3] = { 0.12f, 0.19f, 0.34f };
    const float doorCenterZ = (backZ1 + backZ2) * 0.5f;

    // Swing inward (+Z) around the left edge.
    glPushMatrix();
    glTranslatef(doorCenterX - doorHalfWidth, 0.0f, doorCenterZ);
    glRotatef(-doorAngle, 0.0f, 1.0f, 0.0f);
    glTranslatef(-(doorCenterX - doorHalfWidth), 0.0f, -doorCenterZ);

    kitchenDoor.Draw(
        doorCenterX,
        doorBottomY,
        doorCenterZ,
        doorHalfWidth * 2.0f,
        straightHeight,
        archHeight,
        KrustyKrabLayout::BACK_DOOR_DEPTH,
        RestaurantDoor::FACE_POS_Z,
        textures.door,
        doorEdgeColor
    );

    glPopMatrix();

    glPopAttrib();
}

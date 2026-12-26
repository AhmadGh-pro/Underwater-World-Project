#include <windows.h>
#include <gl.h>
#include <cmath>

#include "RestaurantRoof.h"
#include "KrustyKrabLayout.h"
#include "WoodGeometry.h"

static const float ROOF_PI = 3.14159265f;

// =====================================================
// Draw one textured half-elliptical end cap at either end
// of the roof's X axis. These caps stay wooden and closed.
// =====================================================
static void DrawTexturedRoofEndCap(
    float x,
    float depthRadius,
    float springY,
    float archHeight,
    float centerZ,
    bool rightSide,
    int textureID)
{
    const int segments = 64;

    if (textureID < 0)
        return;

    glBegin(GL_POLYGON);

    if (rightSide)
    {
        glNormal3f(1.0f, 0.0f, 0.0f);

        for (int i = 0; i <= segments; ++i)
        {
            float angle = (float)i * ROOF_PI / segments;
            float z = centerZ - depthRadius * cosf(angle);
            float y = springY + archHeight * sinf(angle);
            float u = ((z - (centerZ - depthRadius)) / (2.0f * depthRadius)) * 2.0f;
            float v = (y - springY) / archHeight * 2.0f;

            glTexCoord2f(u, v);
            glVertex3f(x, y, z);
        }
    }
    else
    {
        glNormal3f(-1.0f, 0.0f, 0.0f);

        for (int i = segments; i >= 0; --i)
        {
            float angle = (float)i * ROOF_PI / segments;
            float z = centerZ - depthRadius * cosf(angle);
            float y = springY + archHeight * sinf(angle);
            float u = ((z - (centerZ - depthRadius)) / (2.0f * depthRadius)) * 2.0f;
            float v = (y - springY) / archHeight * 2.0f;

            glTexCoord2f(u, v);
            glVertex3f(x, y, z);
        }
    }

    glEnd();
}

// =====================================================
// Main roof surface: half-cylinder whose axis follows X.
// Texture U runs across the restaurant width; V follows
// the curved path from front to back.
// =====================================================
void RestaurantRoof::Draw(const RestaurantTextures& textures)
{
    if (textures.roofWood < 0)
        return;

    const int segments = 64;
    const float leftX = KrustyKrabLayout::ROOF_LEFT_X;
    const float rightX = KrustyKrabLayout::ROOF_RIGHT_X;
    const float depthRadius = KrustyKrabLayout::ROOF_DEPTH_RADIUS;
    const float centerZ = KrustyKrabLayout::ROOF_CENTER_Z;
    const float springY = KrustyKrabLayout::ROOF_SPRING_Y;
    const float archHeight = KrustyKrabLayout::ROOF_ARCH_HEIGHT;

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textures.roofWood);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    WoodGeometry::ApplyWetWoodMaterial();

    // Keep exactly the same dark-brown tint as the rear wall.
    glColor3f(0.62f, 0.42f, 0.28f);

    for (int i = 0; i < segments; ++i)
    {
        float a1 = (float)i * ROOF_PI / segments;
        float a2 = (float)(i + 1) * ROOF_PI / segments;

        float z1 = centerZ - depthRadius * cosf(a1);
        float y1 = springY + archHeight * sinf(a1);
        float z2 = centerZ - depthRadius * cosf(a2);
        float y2 = springY + archHeight * sinf(a2);

        // Correct normals for the elliptical barrel surface.
        float ny1 = sinf(a1) / archHeight;
        float nz1 = -cosf(a1) / depthRadius;
        float n1 = sqrtf(ny1 * ny1 + nz1 * nz1);
        ny1 /= n1;
        nz1 /= n1;

        float ny2 = sinf(a2) / archHeight;
        float nz2 = -cosf(a2) / depthRadius;
        float n2 = sqrtf(ny2 * ny2 + nz2 * nz2);
        ny2 /= n2;
        nz2 /= n2;

        float v1 = (float)i / segments * 2.0f;
        float v2 = (float)(i + 1) / segments * 2.0f;

        glBegin(GL_QUADS);

        glNormal3f(0.0f, ny1, nz1);
        glTexCoord2f(0.0f, v1); glVertex3f(leftX, y1, z1);

        glNormal3f(0.0f, ny2, nz2);
        glTexCoord2f(0.0f, v2); glVertex3f(leftX, y2, z2);

        glNormal3f(0.0f, ny2, nz2);
        glTexCoord2f(5.2f, v2); glVertex3f(rightX, y2, z2);

        glNormal3f(0.0f, ny1, nz1);
        glTexCoord2f(5.2f, v1); glVertex3f(rightX, y1, z1);

        glEnd();
    }

    // The closed semicircular ends use the same roof texture.
    glColor3f(0.62f, 0.42f, 0.28f);

    DrawTexturedRoofEndCap(
        leftX, depthRadius, springY, archHeight, centerZ,
        false, textures.roofWood
    );

    DrawTexturedRoofEndCap(
        rightX, depthRadius, springY, archHeight, centerZ,
        true, textures.roofWood
    );

    glPopAttrib();
}

#include <windows.h>
#include <gl.h>
#include <cmath>

#include "RestaurantDoor.h"

static const int DOOR_FACE_ROWS = 64;
static const int DOOR_CURVE_SEGMENTS = 64;
static const float DOOR_PI = 3.14159265f;

// Half-width (in U units) of the painted door inside door.bmp,
// sampled from the bottom (v = 0) to the top (v = 1). The arch in
// the picture is narrower than the opening, so each row is mapped
// to the painted part only and the navy background never shows.
static const int DOOR_OUTLINE_SAMPLES = 33;
static const float DOOR_OUTLINE[DOOR_OUTLINE_SAMPLES] =
{
    0.3438f, 0.3438f, 0.3398f, 0.3408f, 0.3418f, 0.3418f, 0.3438f,
    0.3447f, 0.3457f, 0.3457f, 0.3506f, 0.3506f, 0.3506f, 0.3545f,
    0.3535f, 0.3486f, 0.3516f, 0.3506f, 0.3486f, 0.3516f, 0.3438f,
    0.3408f, 0.3340f, 0.3301f, 0.3193f, 0.3076f, 0.2939f, 0.2725f,
    0.2510f, 0.2256f, 0.1846f, 0.1338f, 0.0059f
};

static float GetDoorTextureHalfU(float v)
{
    float position = v * (float)(DOOR_OUTLINE_SAMPLES - 1);
    int index = (int)position;

    if (index >= DOOR_OUTLINE_SAMPLES - 1)
        return DOOR_OUTLINE[DOOR_OUTLINE_SAMPLES - 1];

    float t = position - (float)index;
    return DOOR_OUTLINE[index] * (1.0f - t) + DOOR_OUTLINE[index + 1] * t;
}

// Keep sin(theta) non-negative at the exact PI endpoint to avoid
// powf(negative, fractionalExponent) producing NaN on some compilers.
static float GetDoorArchFactor(float angle)
{
    float value = sinf(angle);
    if (value < 0.0f)
        value = 0.0f;
    return powf(value, RestaurantDoorShape::ARCH_POWER);
}

// =====================================================
// Return the half-width of the door at a given height.
// This profile is shared conceptually with the wooden
// wall cutout in RestaurantFacade::DrawBack().
// =====================================================
static float GetDoorHalfWidthAtY(
    float halfWidth,
    float y,
    float straightHeight,
    float archHeight)
{
    if (y <= straightHeight)
        return halfWidth;

    float t = (y - straightHeight) / archHeight;

    if (t >= 1.0f)
        return 0.0f;

    if (t <= 0.0f)
        return halfWidth;

    // From y = spring + arch * sin(angle)^power,
    // x = halfWidth * cos(angle).
    float sinAngle = powf(t, 1.0f / RestaurantDoorShape::ARCH_POWER);
    float value = 1.0f - sinAngle * sinAngle;

    if (value < 0.0f)
        value = 0.0f;

    return halfWidth * sqrtf(value);
}

// =====================================================
// Draw one textured front/back face as horizontal strips.
// The mesh boundary follows the arched silhouette, so the
// image's rectangular transparent/black corners are clipped
// by geometry instead of being rendered as black squares.
// =====================================================
static void DrawTexturedDoorFace(
    float halfWidth,
    float straightHeight,
    float archHeight,
    float halfDepth,
    bool frontFace,
    int textureID,
    const float fallbackColor[3])
{
    const float totalHeight = straightHeight + archHeight;

    if (textureID >= 0)
    {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, (GLuint)textureID);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    else
    {
        glDisable(GL_TEXTURE_2D);
        glColor3f(fallbackColor[0], fallbackColor[1], fallbackColor[2]);
    }

    glBegin(GL_QUADS);

    for (int row = 0; row < DOOR_FACE_ROWS; ++row)
    {
        float y0 = totalHeight * (float)row / (float)DOOR_FACE_ROWS;
        float y1 = totalHeight * (float)(row + 1) / (float)DOOR_FACE_ROWS;

        float x0 = GetDoorHalfWidthAtY(
            halfWidth, y0, straightHeight, archHeight);

        float x1 = GetDoorHalfWidthAtY(
            halfWidth, y1, straightHeight, archHeight);

        float v0 = y0 / totalHeight;
        float v1 = y1 / totalHeight;

        float u0 = GetDoorTextureHalfU(v0);
        float u1 = GetDoorTextureHalfU(v1);

        if (frontFace)
        {
            glNormal3f(0.0f, 0.0f, 1.0f);

            glTexCoord2f(0.5f - u0, v0);
            glVertex3f(-x0, y0, halfDepth);

            glTexCoord2f(0.5f + u0, v0);
            glVertex3f(x0, y0, halfDepth);

            glTexCoord2f(0.5f + u1, v1);
            glVertex3f(x1, y1, halfDepth);

            glTexCoord2f(0.5f - u1, v1);
            glVertex3f(-x1, y1, halfDepth);
        }
        else
        {
            glNormal3f(0.0f, 0.0f, -1.0f);

            // Reverse the winding for the back face while keeping
            // the bitmap's left/right orientation consistent.
            glTexCoord2f(0.5f + u0, v0);
            glVertex3f(x0, y0, -halfDepth);

            glTexCoord2f(0.5f - u0, v0);
            glVertex3f(-x0, y0, -halfDepth);

            glTexCoord2f(0.5f - u1, v1);
            glVertex3f(-x1, y1, -halfDepth);

            glTexCoord2f(0.5f + u1, v1);
            glVertex3f(x1, y1, -halfDepth);
        }
    }

    glEnd();
}

// =====================================================
// Public reusable door drawing function.
// The supplied image already contains the outer metal frame,
// so only one textured arched body is drawn (no extra frame).
// =====================================================
void RestaurantDoor::Draw(
    float centerX,
    float baseY,
    float centerZ,
    float width,
    float straightHeight,
    float archHeight,
    float depth,
    Facing facing,
    int doorTexture,
    const float edgeColor[3]
) const
{
    if (width <= 0.0f || straightHeight <= 0.0f ||
        archHeight <= 0.0f || depth <= 0.0f)
        return;

    const float halfWidth = width * 0.5f;
    const float halfDepth = depth * 0.5f;
    const float totalHeight = straightHeight + archHeight;

    glPushAttrib(
        GL_ENABLE_BIT |
        GL_CURRENT_BIT |
        GL_TEXTURE_BIT |
        GL_LIGHTING_BIT
    );

    glPushMatrix();

    // Position the reusable local XY door in the selected wall.
    glTranslatef(centerX, baseY, centerZ);

    switch (facing)
    {
    case FACE_NEG_Z:
        glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
        break;

    case FACE_POS_X:
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        break;

    case FACE_NEG_X:
        glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
        break;

    case FACE_POS_Z:
    default:
        break;
    }

    // -------------------------------------------------
    // 1. Complete front design (including its metal frame).
    // -------------------------------------------------
    DrawTexturedDoorFace(
        halfWidth,
        straightHeight,
        archHeight,
        halfDepth,
        true,
        doorTexture,
        edgeColor
    );

    // -------------------------------------------------
    // 2. Back design. Reuse the same image so the door is
    //    visually complete from either side of the wall.
    // -------------------------------------------------
    DrawTexturedDoorFace(
        halfWidth,
        straightHeight,
        archHeight,
        halfDepth,
        false,
        doorTexture,
        edgeColor
    );

    // -------------------------------------------------
    // 3. Exposed physical thickness: dark blue metal edge.
    // -------------------------------------------------
    glDisable(GL_TEXTURE_2D);
    glColor3f(edgeColor[0], edgeColor[1], edgeColor[2]);

    // Bottom edge.
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(-halfWidth, 0.0f, -halfDepth);
    glVertex3f( halfWidth, 0.0f, -halfDepth);
    glVertex3f( halfWidth, 0.0f,  halfDepth);
    glVertex3f(-halfWidth, 0.0f,  halfDepth);
    glEnd();

    // Left and right vertical edges.
    glBegin(GL_QUADS);

    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-halfWidth, 0.0f, -halfDepth);
    glVertex3f(-halfWidth, straightHeight, -halfDepth);
    glVertex3f(-halfWidth, straightHeight, halfDepth);
    glVertex3f(-halfWidth, 0.0f, halfDepth);

    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(halfWidth, 0.0f, halfDepth);
    glVertex3f(halfWidth, straightHeight, halfDepth);
    glVertex3f(halfWidth, straightHeight, -halfDepth);
    glVertex3f(halfWidth, 0.0f, -halfDepth);

    glEnd();

    // Curved top thickness.
    const int segments = DOOR_CURVE_SEGMENTS;

    for (int i = 0; i < segments; ++i)
    {
        float a1 = DOOR_PI * (float)i / (float)segments;
        float a2 = DOOR_PI * (float)(i + 1) / (float)segments;

        float s1 = GetDoorArchFactor(a1);
        float s2 = GetDoorArchFactor(a2);

        float x1 = halfWidth * cosf(a1);
        float y1 = straightHeight + archHeight * s1;
        float x2 = halfWidth * cosf(a2);
        float y2 = straightHeight + archHeight * s2;

        // Approximate outward normal from the curved segment.
        float nx = (x1 + x2) * 0.5f / (halfWidth * halfWidth);
        float ny = (y1 + y2) * 0.5f / (totalHeight * totalHeight);
        float nlen = sqrtf(nx * nx + ny * ny);
        if (nlen > 0.0f)
        {
            nx /= nlen;
            ny /= nlen;
        }

        glBegin(GL_QUADS);
        glNormal3f(nx, ny, 0.0f);
        glVertex3f(x1, y1, -halfDepth);
        glVertex3f(x2, y2, -halfDepth);
        glVertex3f(x2, y2,  halfDepth);
        glVertex3f(x1, y1,  halfDepth);
        glEnd();
    }

    glPopMatrix();
    glPopAttrib();
}

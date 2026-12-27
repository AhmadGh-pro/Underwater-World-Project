#include <windows.h>
#include <gl.h>
#include <math.h>

#include "RestaurantLamps.h"
#include "KrustyKrabLayout.h"

static const float PI = 3.14159265f;
static const float LAMP_Y = 3.70f;      // height of every lantern

struct LampPlace { int room; float x, z; };

// ---------- Positions (change these to move the lamps) ----------
// Hall: the depth is -0.97 .. 14.49, shared equally in each row.
static const LampPlace LAMPS[] =
{
    { RestaurantLamps::HALL, -3.90f,  1.60f },   // left row
    { RestaurantLamps::HALL, -3.90f,  6.75f },
    { RestaurantLamps::HALL, -3.90f, 11.90f },
    { RestaurantLamps::HALL,  0.00f,  4.20f },   // middle row
    { RestaurantLamps::HALL,  0.00f,  9.35f },
    { RestaurantLamps::HALL,  3.90f,  1.60f },   // right row
    { RestaurantLamps::HALL,  3.90f,  6.75f },
    { RestaurantLamps::HALL,  3.90f, 11.90f },
    { RestaurantLamps::KITCHEN, -1.70f, -3.40f },
    { RestaurantLamps::KITCHEN,  2.60f, -3.40f },
    { RestaurantLamps::RESTROOM, 6.10f, -3.00f }
};
static const int LAMP_COUNT = sizeof(LAMPS) / sizeof(LAMPS[0]);

// Height of the curved roof above a given depth.
static float RoofY(float z)
{
    const float t = (z - 4.29f) / 10.04f;
    return 3.20f + 2.45f * sqrtf(1.0f - t * t);
}

static void Tube(float x, float z, float y1, float r1, float y2, float r2)
{
    glBegin(GL_QUADS);
    for (int i = 0; i < 16; i++)
    {
        const float a = i * 2.0f * PI / 16, b = (i + 1) * 2.0f * PI / 16;
        glNormal3f(cosf(a), 0.0f, sinf(a));
        glVertex3f(x + cosf(a) * r1, y1, z + sinf(a) * r1);
        glVertex3f(x + cosf(a) * r2, y2, z + sinf(a) * r2);
        glNormal3f(cosf(b), 0.0f, sinf(b));
        glVertex3f(x + cosf(b) * r2, y2, z + sinf(b) * r2);
        glVertex3f(x + cosf(b) * r1, y1, z + sinf(b) * r1);
    }
    glEnd();
}

// The scene is at night when the world light is weak.
bool RestaurantLamps::IsNight() const
{
    float diffuse[4];
    glGetLightfv(GL_LIGHT1, GL_DIFFUSE, diffuse);
    return diffuse[0] < 0.5f;
}

void RestaurantLamps::Draw() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);
    glEnable(GL_NORMALIZE);

    const bool night = IsNight();
    for (int i = 0; i < LAMP_COUNT; i++)
        DrawLantern(LAMPS[i].x, LAMPS[i].z, night);

    glPopAttrib();
}

void RestaurantLamps::DrawLantern(float x, float z, bool night) const
{
    glEnable(GL_LIGHTING);

    glColor3f(0.62f, 0.47f, 0.25f);                                // rope
    Tube(x, z, LAMP_Y + 0.30f, 0.018f, RoofY(z), 0.018f);

    glColor3f(0.10f, 0.10f, 0.12f);                                // metal
    Tube(x, z, LAMP_Y + 0.19f, 0.19f, LAMP_Y + 0.31f, 0.03f);
    Tube(x, z, LAMP_Y - 0.25f, 0.13f, LAMP_Y - 0.17f, 0.17f);
    Tube(x, z, LAMP_Y - 0.25f, 0.00f, LAMP_Y - 0.25f, 0.13f);

    // The glass shines by itself at night.
    if (night)
        glDisable(GL_LIGHTING);

    glColor3f(1.0f, night ? 0.90f : 0.75f, night ? 0.45f : 0.20f);
    Tube(x, z, LAMP_Y - 0.17f, 0.15f, LAMP_Y + 0.19f, 0.13f);
}

bool RestaurantLamps::BeginRoomLight(int room) const
{
    if (!IsNight())
        return false;

    glPushAttrib(GL_ALL_ATTRIB_BITS);

    // Keep the light inside this room with four clip planes.
    float minX = -7.90f, maxX = 7.90f, minZ = -1.06f, maxZ = 14.60f;
    if (room == KITCHEN)  { minX = -3.45f; maxX = 4.50f; minZ = -6.10f; maxZ = -1.06f; }
    if (room == RESTROOM) { minX =  4.50f; maxX = 7.90f; minZ = -6.10f; maxZ = -1.06f; }

    const GLdouble planes[4][4] =
    {
        {  1.0, 0.0,  0.0, -minX }, { -1.0, 0.0,  0.0, maxX },
        {  0.0, 0.0,  1.0, -minZ }, {  0.0, 0.0, -1.0, maxZ }
    };
    for (int i = 0; i < 4; i++)
    {
        glClipPlane(GL_CLIP_PLANE0 + i, planes[i]);
        glEnable(GL_CLIP_PLANE0 + i);
    }

    // Only the lamps of this room are on (at most 8 at once).
    const float none[4]    = { 0.0f, 0.0f, 0.0f, 1.0f };
    const float ambient[4] = { 0.025f, 0.018f, 0.010f, 1.0f };
    const float diffuse[4] = { 0.90f, 0.68f, 0.38f, 1.0f };

    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, none);
    for (int i = 0; i < 8; i++)
        glDisable(GL_LIGHT0 + i);

    int light = 0;
    for (int i = 0; i < LAMP_COUNT && light < 8; i++)
    {
        if (LAMPS[i].room != room)
            continue;

        const float position[4] = { LAMPS[i].x, LAMP_Y - 0.35f, LAMPS[i].z, 1.0f };
        const GLenum id = GL_LIGHT0 + light;

        glLightfv(id, GL_AMBIENT, ambient);
        glLightfv(id, GL_DIFFUSE, diffuse);
        glLightfv(id, GL_SPECULAR, none);
        glLightfv(id, GL_POSITION, position);
        glLightf(id, GL_CONSTANT_ATTENUATION, 0.8f);
        glLightf(id, GL_LINEAR_ATTENUATION, 0.0f);
        glLightf(id, GL_QUADRATIC_ATTENUATION, 0.08f);
        glEnable(id);
        light++;
    }

    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);
    glDisable(GL_FOG);

    // The lamp light is added on top of the night picture.
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);
    glDepthFunc(GL_LEQUAL);
    glDepthMask(GL_FALSE);
	glEnable(GL_POLYGON_OFFSET_FILL);
	glPolygonOffset(-1.0f, -2.0f);

    return true;
}

void RestaurantLamps::EndRoomLight() const
{
    glPopAttrib();      // also restores the world lights
}

// One strip of ground light: bright at the glass, fading outwards.
// (x1,z1)-(x2,z2) is the glass line, (ox,oz) points outside.
static void GlowStrip(float x1, float z1, float x2, float z2,
                      float ox, float oz)
{
    const int STEPS = 14;
    const float LENGTH = 4.0f, y = 0.07f;

    glBegin(GL_QUADS);
    for (int i = 0; i < STEPS; i++)
    {
        const float a = (float)i / STEPS, b = (float)(i + 1) / STEPS;
        const float alphaA = 0.34f * (1.0f - a) * (1.0f - a);
        const float alphaB = 0.34f * (1.0f - b) * (1.0f - b);

        glColor4f(1.0f, 0.75f, 0.35f, alphaA);
        glVertex3f(x1 + ox * a * LENGTH, y, z1 + oz * a * LENGTH);
        glVertex3f(x2 + ox * a * LENGTH, y, z2 + oz * a * LENGTH);
        glColor4f(1.0f, 0.75f, 0.35f, alphaB);
        glVertex3f(x2 + ox * b * LENGTH, y, z2 + oz * b * LENGTH);
        glVertex3f(x1 + ox * b * LENGTH, y, z1 + oz * b * LENGTH);
    }
    glEnd();
}

void RestaurantLamps::DrawOutsideGlow() const
{
    if (!IsNight())
        return;

    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    glDisable(GL_CULL_FACE);
    glDisable(GL_FOG);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDepthMask(GL_FALSE);

    const float front = KrustyKrabLayout::FRONT_GLASS_Z + 0.10f;

    GlowStrip(-7.90f, -0.97f, -7.90f, front, -1.0f, 0.0f);    // left glass
    GlowStrip( 7.90f, -0.97f,  7.90f, front,  1.0f, 0.0f);    // right glass
    GlowStrip(-7.90f, front,   7.90f, front,  0.0f, 1.0f);    // front glass

    glPopAttrib();
}

#include <windows.h>
#include <gl.h>
#include <math.h>

#include "RestaurantOffice.h"
#include "KrustyKrabLayout.h"

static const float PI = 3.14159265f;

// ---------- Placement (change these to move things) ----------
static const float ROOM_X      = -5.55f;   // middle of the office
static const float DESK_Z      = -4.35f;
static const float CAPTAIN_Z   = -5.25f;
static const float CHAIRS_Z    = -3.00f;
static const float CHAIR_GAP   = 0.90f;    // from the middle
static const float LAMP_Y      = 2.70f;
static const float LAMP_Z      = -3.40f;
static const float ROPE_TOP_Y  = 4.80f;    // roof above the lamp
static const float LEFT_X      = -7.65f;   // glass wall
static const float MANAGER_Z      = -5.08f;  // behind the desk
static const float MANAGER_LIFT   = 0.45f;   // height above the floor
static const float MANAGER_HEIGHT = 2.00f;
static const float MANAGER_YAW    = 0.0f;    // 0 = facing the door

// Box with a normal on every face.
static void Box(float x1, float y1, float z1, float x2, float y2, float z2)
{
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);
    glVertex3f(x1, y1, z2); glVertex3f(x2, y1, z2); glVertex3f(x2, y2, z2); glVertex3f(x1, y2, z2);
    glNormal3f(0, 0, -1);
    glVertex3f(x2, y1, z1); glVertex3f(x1, y1, z1); glVertex3f(x1, y2, z1); glVertex3f(x2, y2, z1);
    glNormal3f(-1, 0, 0);
    glVertex3f(x1, y1, z1); glVertex3f(x1, y1, z2); glVertex3f(x1, y2, z2); glVertex3f(x1, y2, z1);
    glNormal3f(1, 0, 0);
    glVertex3f(x2, y1, z2); glVertex3f(x2, y1, z1); glVertex3f(x2, y2, z1); glVertex3f(x2, y2, z2);
    glNormal3f(0, 1, 0);
    glVertex3f(x1, y2, z2); glVertex3f(x2, y2, z2); glVertex3f(x2, y2, z1); glVertex3f(x1, y2, z1);
    glNormal3f(0, -1, 0);
    glVertex3f(x1, y1, z1); glVertex3f(x2, y1, z1); glVertex3f(x2, y1, z2); glVertex3f(x1, y1, z2);
    glEnd();
}

// Upright tube; a0..a1 (degrees) allows drawing only a part of it.
static void Tube(float x, float z, float y1, float r1, float y2, float r2,
                 float a0 = 0.0f, float a1 = 360.0f)
{
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= 24; i++)
    {
        const float a = (a0 + (a1 - a0) * i / 24.0f) * PI / 180.0f;
        glNormal3f(cosf(a), 0.0f, sinf(a));
        glVertex3f(x + cosf(a) * r2, y2, z + sinf(a) * r2);
        glVertex3f(x + cosf(a) * r1, y1, z + sinf(a) * r1);
    }
    glEnd();
}

static void Cap(float x, float y, float z, float r)
{
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(x, y, z);
    for (int i = 0; i <= 24; i++)
    {
        const float a = i * 2.0f * PI / 24;
        glVertex3f(x + cosf(a) * r, y, z - sinf(a) * r);
    }
    glEnd();
}

// Flat surface split into a grid so the lamp lights it smoothly.
static void Grid(float ox, float oy, float oz,
                 float ux, float uy, float uz,
                 float vx, float vy, float vz,
                 float nx, float ny, float nz)
{
    const int N = 20;

    glNormal3f(nx, ny, nz);
    for (int j = 0; j < N; j++)
    {
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= N; i++)
        {
            for (int k = 1; k >= 0; k--)
            {
                const float a = (float)i / N, b = (float)(j + k) / N;
                glVertex3f(ox + ux * a + vx * b,
                           oy + uy * a + vy * b,
                           oz + uz * a + vz * b);
            }
        }
        glEnd();
    }
}

void RestaurantOffice::Initialize()
{
    manager.Load("models/Office", "krabs.mdl");
}

// The manager model, behind his desk.
void RestaurantOffice::DrawManager() const
{
    manager.Draw(ROOM_X, KrustyKrabLayout::FLOOR_Y + MANAGER_LIFT, MANAGER_Z,
                 MANAGER_YAW, MANAGER_HEIGHT);
}

// The scene is at night when the world light is weak.
bool RestaurantOffice::IsNight() const
{
    float diffuse[4];
    glGetLightfv(GL_LIGHT1, GL_DIFFUSE, diffuse);
    return diffuse[0] < 0.5f;
}

void RestaurantOffice::Draw() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);

    DrawFurniture();
    DrawSafeWheel();
    DrawLamp(IsNight());
    DrawManager();

    glPopAttrib();
}

void RestaurantOffice::DrawFurniture() const
{
    const float f = KrustyKrabLayout::FLOOR_Y;

    // Desk: a blue sea chest with golden straps and keyhole.
    const float x1 = ROOM_X - 0.85f, x2 = ROOM_X + 0.85f;
    const float z1 = DESK_Z - 0.38f, z2 = DESK_Z + 0.38f;

    glColor3f(0.13f, 0.22f, 0.40f);
    Box(x1, f, z1, x2, f + 0.82f, z2);
    glColor3f(0.17f, 0.29f, 0.50f);
    Box(x1 - 0.05f, f + 0.82f, z1 - 0.05f, x2 + 0.05f, f + 0.96f, z2 + 0.05f);

    glColor3f(0.45f, 0.28f, 0.12f);                       // straps
    for (int s = -1; s <= 1; s += 2)
    {
        const float c = ROOM_X + s * 0.45f;
        Box(c - 0.06f, f, z1 - 0.06f, c + 0.06f, f + 0.98f, z2 + 0.06f);
    }

    glColor3f(0.92f, 0.68f, 0.15f);
    for (int s = -1; s <= 1; s += 2)                      // corners
    {
        const float c = ROOM_X + s * 0.85f;
        Box(c - 0.07f, f, z2 - 0.06f, c + 0.07f, f + 0.14f, z2 + 0.02f);
        Box(c - 0.07f, f + 0.68f, z2 - 0.06f, c + 0.07f, f + 0.82f, z2 + 0.02f);
    }
    Box(ROOM_X - 0.13f, f + 0.48f, z2, ROOM_X + 0.13f, f + 0.82f, z2 + 0.03f);
    glColor3f(0.05f, 0.05f, 0.08f);                       // keyhole
    Box(ROOM_X - 0.04f, f + 0.62f, z2 + 0.03f, ROOM_X + 0.04f, f + 0.72f, z2 + 0.04f);
    Box(ROOM_X - 0.02f, f + 0.52f, z2 + 0.03f, ROOM_X + 0.02f, f + 0.63f, z2 + 0.04f);

    // Captain chair behind the desk.
    glColor3f(0.42f, 0.06f, 0.08f);
    Box(ROOM_X - 0.34f, f + 0.55f, CAPTAIN_Z - 0.28f, ROOM_X + 0.34f, f + 0.72f, CAPTAIN_Z + 0.25f);
    Box(ROOM_X - 0.30f, f + 0.72f, CAPTAIN_Z - 0.28f, ROOM_X + 0.30f, f + 1.95f, CAPTAIN_Z - 0.16f);
    glColor3f(0.72f, 0.45f, 0.12f);
    for (int s = -1; s <= 1; s += 2)
    {
        const float c = ROOM_X + s * 0.36f;
        Tube(c, CAPTAIN_Z - 0.22f, f, 0.07f, f + 2.02f, 0.07f);
        Tube(c, CAPTAIN_Z - 0.22f, f + 2.02f, 0.10f, f + 2.16f, 0.02f);
        Tube(c, CAPTAIN_Z + 0.22f, f, 0.07f, f + 0.72f, 0.07f);
    }

    DrawBarrelChair(ROOM_X - CHAIR_GAP, CHAIRS_Z);
    DrawBarrelChair(ROOM_X + CHAIR_GAP, CHAIRS_Z);
}

// Swivel chair made from a barrel; its open side faces the desk (-Z).
void RestaurantOffice::DrawBarrelChair(float x, float z) const
{
    const float f = KrustyKrabLayout::FLOOR_Y;

    glColor3f(0.30f, 0.13f, 0.06f);                       // foot
    Box(x - 0.36f, f, z - 0.05f, x + 0.36f, f + 0.08f, z + 0.05f);
    Box(x - 0.05f, f, z - 0.36f, x + 0.05f, f + 0.08f, z + 0.36f);
    Tube(x, z, f + 0.06f, 0.09f, f + 0.36f, 0.09f);

    glColor3f(0.55f, 0.27f, 0.10f);                       // barrel
    Tube(x, z, f + 0.34f, 0.30f, f + 0.56f, 0.39f);
    Tube(x, z, f + 0.56f, 0.39f, f + 0.76f, 0.36f);
    Tube(x, z, f + 0.76f, 0.36f, f + 1.32f, 0.32f, 0.0f, 180.0f);

    glColor3f(0.38f, 0.48f, 0.68f);                       // hoops
    Tube(x, z, f + 0.42f, 0.34f, f + 0.50f, 0.375f);
    Tube(x, z, f + 0.92f, 0.362f, f + 1.02f, 0.355f, 0.0f, 180.0f);

    glColor3f(0.55f, 0.07f, 0.09f);                       // cushion
    Cap(x, f + 0.77f, z, 0.34f);
}

// Round safe handle on the back wall.
void RestaurantOffice::DrawSafeWheel() const
{
    const float wall = KrustyKrabLayout::BACK_WALL_INNER_Z;
    const float x = ROOM_X + 1.05f, y = 2.30f;

    glPushMatrix();
    glTranslatef(x, y, wall);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);      // tube axis -> +Z

    glColor3f(0.50f, 0.62f, 0.82f);
    Tube(0, 0, 0.00f, 0.50f, 0.07f, 0.50f);              // plate
    glColor3f(0.30f, 0.38f, 0.60f);
    Tube(0, 0, 0.07f, 0.36f, 0.14f, 0.36f);
    glPopMatrix();

    // Faces of the plate and the knob, built as thin discs.
    const float z = wall + 0.075f;
    const float radius[4] = { 0.50f, 0.36f, 0.22f, 0.09f };
    const float shade[4][3] =
    {
        { 0.55f, 0.68f, 0.88f }, { 0.32f, 0.40f, 0.64f },
        { 0.18f, 0.20f, 0.42f }, { 0.60f, 0.72f, 0.90f }
    };

    for (int r = 0; r < 4; r++)
    {
        glColor3fv(shade[r]);
        glNormal3f(0, 0, 1);
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(x, y, z + r * 0.035f);
        for (int i = 0; i <= 32; i++)
        {
            const float a = i * 2.0f * PI / 32;
            glVertex3f(x + cosf(a) * radius[r], y + sinf(a) * radius[r], z + r * 0.035f);
        }
        glEnd();
    }

    // Eight handles around the wheel.
    glColor3f(0.55f, 0.68f, 0.88f);
    for (int i = 0; i < 8; i++)
    {
        glPushMatrix();
        glTranslatef(x, y, z + 0.05f);
        glRotatef(i * 45.0f, 0.0f, 0.0f, 1.0f);
        Box(0.34f, -0.035f, -0.03f, 0.62f, 0.035f, 0.03f);
        Box(0.60f, -0.065f, -0.05f, 0.72f, 0.065f, 0.05f);
        glPopMatrix();
    }
}

// Lantern hanging from the roof on a rope.
void RestaurantOffice::DrawLamp(bool night) const
{
    glColor3f(0.62f, 0.47f, 0.25f);                       // rope
    Tube(ROOM_X, LAMP_Z, LAMP_Y + 0.30f, 0.018f, ROPE_TOP_Y, 0.018f);

    glColor3f(0.10f, 0.10f, 0.12f);                       // metal parts
    Tube(ROOM_X, LAMP_Z, LAMP_Y + 0.19f, 0.19f, LAMP_Y + 0.31f, 0.04f);
    Tube(ROOM_X, LAMP_Z, LAMP_Y - 0.25f, 0.15f, LAMP_Y - 0.17f, 0.17f);
    Cap(ROOM_X, LAMP_Y - 0.25f, LAMP_Z, 0.15f);

    // The glass shines by itself at night.
    if (night)
        glDisable(GL_LIGHTING);

    glColor3f(1.0f, night ? 0.90f : 0.75f, night ? 0.45f : 0.20f);
    Tube(ROOM_X, LAMP_Z, LAMP_Y - 0.17f, 0.15f, LAMP_Y + 0.19f, 0.13f);
    glEnable(GL_LIGHTING);
}

// Plain copies of the office walls and floor, used to add light.
void RestaurantOffice::DrawRoomSurfaces() const
{
    const float f = KrustyKrabLayout::FLOOR_Y + 0.004f;
    const float back = KrustyKrabLayout::BACK_WALL_INNER_Z + 0.006f;
    const float front = KrustyKrabLayout::ROOM_PARTITION_BACK_Z - 0.006f;
    const float right = KrustyKrabLayout::OFFICE_KITCHEN_WALL_CENTER_X - 0.096f;
    const float top = 3.60f;

    Grid(LEFT_X, f, back,  right - LEFT_X, 0, 0,  0, 0, front - back,  0, 1, 0);
    Grid(LEFT_X, f, back,  right - LEFT_X, 0, 0,  0, top - f, 0,       0, 0, 1);

    // Divider wall, leaving the inner door free.
    const float d1 = KrustyKrabLayout::KITCHEN_OFFICE_DOOR_CENTER_Z -
                     KrustyKrabLayout::KITCHEN_OFFICE_DOOR_HALF_WIDTH;
    const float d2 = d1 + 2.0f * KrustyKrabLayout::KITCHEN_OFFICE_DOOR_HALF_WIDTH;
    const float dTop = KrustyKrabLayout::KITCHEN_OFFICE_DOOR_SPRING_Y +
                       KrustyKrabLayout::KITCHEN_OFFICE_DOOR_ARCH_HEIGHT;

    Grid(right, f, back,  0, 0, d1 - back,   0, top - f, 0,     -1, 0, 0);
    Grid(right, f, d2,    0, 0, front - d2,  0, top - f, 0,     -1, 0, 0);
    Grid(right, dTop, d1, 0, 0, d2 - d1,     0, top - dTop, 0,  -1, 0, 0);

    // Partition with the door to the dining hall.
    const float e1 = KrustyKrabLayout::OFFICE_DOOR_CENTER_X -
                     KrustyKrabLayout::OFFICE_DOOR_HALF_WIDTH;
    const float e2 = e1 + 2.0f * KrustyKrabLayout::OFFICE_DOOR_HALF_WIDTH;
    const float eTop = KrustyKrabLayout::OFFICE_DOOR_SPRING_Y +
                       KrustyKrabLayout::OFFICE_DOOR_ARCH_HEIGHT;

    Grid(LEFT_X, f, front,  e1 - LEFT_X, 0, 0,  0, top - f, 0,     0, 0, -1);
    Grid(e2, f, front,      right - e2, 0, 0,   0, top - f, 0,     0, 0, -1);
    Grid(e1, eTop, front,   e2 - e1, 0, 0,      0, top - eTop, 0,  0, 0, -1);
}

// Warm light leaving through the glass onto the ground outside.
void RestaurantOffice::DrawWindowGlow() const
{
    const int N = 16;
    const float startX = -7.80f, endX = -12.0f, y = 0.07f;
    const float z1 = -5.60f, z2 = -1.20f;

    glNormal3f(0, 1, 0);
    for (int i = 0; i < N; i++)
    {
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= N; j++)
        {
            for (int k = 0; k < 2; k++)
            {
                const float t = (float)(i + k) / N;      // away from glass
                const float s = (float)j / N;            // across
                const float spread = 1.4f * t;
                const float edge = sinf(s * PI);
                const float alpha = 0.45f * (1.0f - t) * (1.0f - t) * edge;

                glColor4f(1.0f, 0.75f, 0.35f, alpha);
                glVertex3f(startX + (endX - startX) * t, y,
                           (z1 - spread) + (z2 - z1 + 2.0f * spread) * s);
            }
        }
        glEnd();
    }

    // A faint warm tint on the window itself.
    glColor4f(1.0f, 0.75f, 0.35f, 0.10f);
    glBegin(GL_QUADS);
    glVertex3f(-7.70f, KrustyKrabLayout::FRONT_BASE_Y, z1);
    glVertex3f(-7.70f, KrustyKrabLayout::FRONT_BASE_Y, z2);
    glVertex3f(-7.70f, 3.20f, z2);
    glVertex3f(-7.70f, 3.20f, z1);
    glEnd();
}

void RestaurantOffice::DrawLampLight() const
{
    if (!IsNight())
        return;

    glPushAttrib(GL_ALL_ATTRIB_BITS);

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);
    glDisable(GL_FOG);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);

    // Only the lamp is active during this pass.
    glEnable(GL_LIGHTING);
    glDisable(GL_LIGHT0);
    glDisable(GL_LIGHT1);
    glDisable(GL_LIGHT2);

    const float none[4]     = { 0.0f, 0.0f, 0.0f, 1.0f };
    const float ambient[4]  = { 0.20f, 0.14f, 0.07f, 1.0f };
    const float diffuse[4]  = { 1.00f, 0.75f, 0.40f, 1.0f };
    const float position[4] = { ROOM_X, LAMP_Y - 0.35f, LAMP_Z, 1.0f };

    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, none);
    glLightfv(GL_LIGHT7, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT7, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT7, GL_SPECULAR, none);
    glLightfv(GL_LIGHT7, GL_POSITION, position);
    glLightf(GL_LIGHT7, GL_CONSTANT_ATTENUATION, 0.7f);
    glLightf(GL_LIGHT7, GL_QUADRATIC_ATTENUATION, 0.07f);
    glEnable(GL_LIGHT7);

    // result = old color * (1 + lamp light): brightens what is there.
    glEnable(GL_BLEND);
    glBlendFunc(GL_DST_COLOR, GL_ONE);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_POLYGON_OFFSET_FILL);      // stops night flickering
    glPolygonOffset(-1.0f, -2.0f);
    glDepthMask(GL_FALSE);

    for (int pass = 0; pass < 2; pass++)
    {
        glColor3f(1.0f, 1.0f, 1.0f);
        DrawRoomSurfaces();
        DrawFurniture();
        DrawSafeWheel();
        DrawManager();
    }

    // Light spilling outside.
    glDisable(GL_LIGHTING);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    DrawWindowGlow();

    glPopAttrib();
}

#include <windows.h>
#include <gl.h>
#include <math.h>

#include "RestaurantKitchen.h"
#include "KrustyKrabLayout.h"

static const float PI = 3.14159265f;

// ---------- Placement (change these to move things) ----------
static const float RIGHT_WALL = 4.40f;     // face of the restroom divider
static const float STOVE_X    = 0.0f;      // under the serving window
static const float FRYER_GAP  = 0.95f;     // fryer to the right of the stove
static const float CUPBOARD_X = 2.85f;     // on the back wall
static const float CHEF_X      = 0.22f;    // SpongeBob, in front of the stove
static const float CHEF_Z      = -2.55f;
static const float CHEF_YAW    = 0.0f;     // 0 = facing the stove (+Z)
static const float CHEF_HEIGHT = 1.80f;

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

// Upright round part; different radii make a cone.
static void Tube(float x, float z, float y1, float r1, float y2, float r2)
{
    glBegin(GL_QUADS);
    for (int i = 0; i < 24; i++)
    {
        const float a = i * 2.0f * PI / 24, b = (i + 1) * 2.0f * PI / 24;
        glNormal3f(cosf(a), 0.0f, sinf(a));
        glVertex3f(x + cosf(a) * r1, y1, z + sinf(a) * r1);
        glVertex3f(x + cosf(a) * r2, y2, z + sinf(a) * r2);
        glNormal3f(cosf(b), 0.0f, sinf(b));
        glVertex3f(x + cosf(b) * r2, y2, z + sinf(b) * r2);
        glVertex3f(x + cosf(b) * r1, y1, z + sinf(b) * r1);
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

bool RestaurantKitchen::Initialize()
{
    return chef.Load("models/Kitchen", "spongebob.mdl");
}

void RestaurantKitchen::DrawChef() const
{
    chef.Draw(CHEF_X, KrustyKrabLayout::FLOOR_Y, CHEF_Z,
              CHEF_YAW, CHEF_HEIGHT);
}

void RestaurantKitchen::Draw() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);

    // Stove, fryer and hood are built facing -X, then turned to
    // stand against the front wall, under the serving window.
    glPushMatrix();
    glTranslatef(STOVE_X, 0.0f, KrustyKrabLayout::ROOM_PARTITION_BACK_Z);
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
    DrawStove();
    DrawFryer();
    DrawHood();
    glPopMatrix();

    DrawCupboard();
    DrawSauceTable();
    DrawShelves();
    DrawBarrel(3.95f, -1.65f);
    DrawBarrel(3.95f, -2.30f);
    DrawChest();

    glPopAttrib();
}

void RestaurantKitchen::DrawStove() const
{
    const float f = KrustyKrabLayout::FLOOR_Y;
    const float x1 = -0.75f, x2 = 0.0f;      // x2 is the wall
    const float z1 = -0.45f, z2 = 0.45f;

    glColor3f(0.20f, 0.24f, 0.32f);
    Box(x1, f, z1, x2, f + 0.90f, z2);

    glColor3f(0.10f, 0.11f, 0.15f);                         // oven door
    Box(x1 - 0.02f, f + 0.12f, z1 + 0.10f, x1, f + 0.62f, z2 - 0.10f);
    glColor3f(0.95f, 0.55f, 0.15f);                         // window
    Box(x1 - 0.03f, f + 0.24f, z1 + 0.22f, x1 - 0.02f, f + 0.46f, z2 - 0.22f);
    glColor3f(0.70f, 0.74f, 0.80f);                         // handle
    Box(x1 - 0.08f, f + 0.65f, z1 + 0.15f, x1 - 0.04f, f + 0.69f, z2 - 0.15f);
    for (int i = 0; i < 4; i++)                             // knobs
    {
        const float z = z1 + 0.18f + i * 0.18f;
        Box(x1 - 0.05f, f + 0.76f, z - 0.035f, x1, f + 0.83f, z + 0.035f);
    }

    for (int i = 0; i < 4; i++)                             // burners
    {
        const float x = x1 + 0.18f + (i / 2) * 0.30f;
        const float z = -0.20f + (i % 2) * 0.40f;
        glColor3f(0.05f, 0.05f, 0.06f);
        Cap(x, f + 0.905f, z, 0.13f);
        glColor3f(0.45f, 0.45f, 0.50f);
        Cap(x, f + 0.908f, z, 0.06f);
    }
}

void RestaurantKitchen::DrawFryer() const
{
    const float f = KrustyKrabLayout::FLOOR_Y;
    const float x1 = -0.72f, x2 = 0.0f;
    const float z1 = FRYER_GAP - 0.45f, z2 = FRYER_GAP + 0.45f;

    glColor3f(0.62f, 0.66f, 0.72f);                         // steel body
    Box(x1, f, z1, x2, f + 0.82f, z2);
    Box(x1, f + 0.82f, z1, x1 + 0.07f, f + 0.94f, z2);      // rim
    Box(x2 - 0.07f, f + 0.82f, z1, x2, f + 0.94f, z2);
    Box(x1, f + 0.82f, z1, x2, f + 0.94f, z1 + 0.06f);
    Box(x1, f + 0.82f, z2 - 0.06f, x2, f + 0.94f, z2);
    Box(x1, f + 0.82f, FRYER_GAP - 0.03f, x2, f + 0.93f, FRYER_GAP + 0.03f);

    glColor3f(0.90f, 0.66f, 0.12f);                         // oil
    Box(x1 + 0.07f, f + 0.82f, z1 + 0.06f, x2 - 0.07f, f + 0.87f, z2 - 0.06f);

    for (int s = -1; s <= 1; s += 2)                        // baskets
    {
        const float z = FRYER_GAP + s * 0.22f;
        glColor3f(0.30f, 0.32f, 0.36f);
        Box(x1 + 0.14f, f + 0.88f, z - 0.13f, x2 - 0.16f, f + 0.96f, z + 0.13f);
        glColor3f(0.08f, 0.08f, 0.08f);
        Box(x1 - 0.16f, f + 0.95f, z - 0.02f, x1 + 0.16f, f + 0.98f, z + 0.02f);
    }

    glColor3f(0.20f, 0.24f, 0.32f);                         // front door
    Box(x1 - 0.02f, f + 0.10f, z1 + 0.08f, x1, f + 0.66f, z2 - 0.08f);
}

// Extractor hood above the stove and the fryer.
void RestaurantKitchen::DrawHood() const
{
    const float z = FRYER_GAP * 0.5f;
    const float x1 = -0.95f, x2 = 0.0f;
    const float low = 2.30f, high = 2.80f;
    const float z1 = -0.55f, z2 = FRYER_GAP + 0.55f;
    const float tx = -0.45f, t1 = z - 0.28f, t2 = z + 0.28f;

    glColor3f(0.30f, 0.38f, 0.48f);
    glBegin(GL_QUADS);                                      // sloped sides
    glNormal3f(-1.0f, 1.0f, 0.0f);
    glVertex3f(x1, low, z1); glVertex3f(x1, low, z2); glVertex3f(tx, high, t2); glVertex3f(tx, high, t1);
    glNormal3f(0.0f, 1.0f, 1.0f);
    glVertex3f(x1, low, z2); glVertex3f(x2, low, z2); glVertex3f(x2, high, t2); glVertex3f(tx, high, t2);
    glNormal3f(0.0f, 1.0f, -1.0f);
    glVertex3f(x2, low, z1); glVertex3f(x1, low, z1); glVertex3f(tx, high, t1); glVertex3f(x2, high, t1);
    glEnd();

    glColor3f(0.20f, 0.26f, 0.34f);
    Box(x1 - 0.03f, low - 0.10f, z1 - 0.03f, x2, low, z2 + 0.03f);   // edge
    Box(tx, high, t1, x2, 5.25f, t2);                                // chimney
}

// Tall blue cupboard with two doors and crates on top.
void RestaurantKitchen::DrawCupboard() const
{
    const float f = KrustyKrabLayout::FLOOR_Y;
    const float back = KrustyKrabLayout::BACK_WALL_INNER_Z;
    const float x1 = CUPBOARD_X - 0.65f, x2 = CUPBOARD_X + 0.65f;
    const float front = back + 0.62f;

    glColor3f(0.22f, 0.42f, 0.70f);
    Box(x1, f, back, x2, f + 2.30f, front);
    glColor3f(0.30f, 0.54f, 0.84f);
    Box(x1 + 0.06f, f + 0.10f, front, CUPBOARD_X - 0.02f, f + 2.20f, front + 0.03f);
    Box(CUPBOARD_X + 0.02f, f + 0.10f, front, x2 - 0.06f, f + 2.20f, front + 0.03f);
    glColor3f(0.10f, 0.14f, 0.24f);
    Box(CUPBOARD_X - 0.11f, f + 1.05f, front + 0.03f, CUPBOARD_X - 0.07f, f + 1.35f, front + 0.07f);
    Box(CUPBOARD_X + 0.07f, f + 1.05f, front + 0.03f, CUPBOARD_X + 0.11f, f + 1.35f, front + 0.07f);

    glColor3f(0.86f, 0.68f, 0.22f);
    Box(x1 + 0.08f, f + 2.30f, back + 0.05f, CUPBOARD_X - 0.02f, f + 2.68f, front - 0.08f);
    Box(CUPBOARD_X + 0.06f, f + 2.30f, back + 0.08f, x2 - 0.10f, f + 2.56f, front - 0.05f);
}

// Table with sauce bottles and utensils hanging above it.
void RestaurantKitchen::DrawSauceTable() const
{
    const float f = KrustyKrabLayout::FLOOR_Y;
    const float back = KrustyKrabLayout::BACK_WALL_INNER_Z;
    const float x1 = -3.05f, x2 = -0.80f;

    glColor3f(0.16f, 0.36f, 0.42f);
    Box(x1, f + 0.82f, back, x2, f + 0.94f, back + 0.66f);
    Box(x1 + 0.08f, f + 0.25f, back + 0.06f, x2 - 0.08f, f + 0.34f, back + 0.58f);
    for (int i = 0; i < 2; i++)
    {
        const float x = (i == 0) ? x1 + 0.05f : x2 - 0.15f;
        Box(x, f, back + 0.04f, x + 0.10f, f + 0.82f, back + 0.14f);
        Box(x, f, back + 0.50f, x + 0.10f, f + 0.82f, back + 0.60f);
    }

    const float colors[5][3] =
    {
        { 0.95f, 0.80f, 0.15f }, { 0.95f, 0.90f, 0.75f }, { 0.85f, 0.12f, 0.10f },
        { 0.95f, 0.50f, 0.10f }, { 0.80f, 0.10f, 0.12f }
    };
    for (int i = 0; i < 5; i++)
    {
        const float x = x1 + 0.30f + i * 0.41f, z = back + 0.32f;
        glColor3fv(colors[i]);
        Tube(x, z, f + 0.94f, 0.10f, f + 1.24f, 0.10f);
        Tube(x, z, f + 1.24f, 0.10f, f + 1.32f, 0.04f);
        glColor3f(0.75f, 0.78f, 0.82f);
        Tube(x, z, f + 1.32f, 0.04f, f + 1.40f, 0.04f);
    }

    glColor3f(0.80f, 0.62f, 0.20f);                         // rail
    Box(x1 + 0.10f, 2.35f, back + 0.02f, x2 - 0.10f, 2.41f, back + 0.08f);
    glColor3f(0.16f, 0.22f, 0.30f);                         // utensils
    for (int i = 0; i < 5; i++)
    {
        const float x = x1 + 0.35f + i * 0.40f;
        Box(x - 0.018f, 1.90f, back + 0.04f, x + 0.018f, 2.35f, back + 0.07f);
        if (i % 2)
            Box(x - 0.09f, 1.68f, back + 0.04f, x + 0.09f, 1.90f, back + 0.07f);
        else
            Box(x - 0.05f, 1.74f, back + 0.04f, x + 0.05f, 1.90f, back + 0.09f);
    }
}

// Two wooden shelves with stacks of plates on the front wall.
void RestaurantKitchen::DrawShelves() const
{
    const float wall = KrustyKrabLayout::ROOM_PARTITION_BACK_Z;
    const float x1 = -3.20f, x2 = -1.70f;

    for (int level = 0; level < 2; level++)
    {
        const float y = 1.50f + level * 0.65f;

        glColor3f(0.42f, 0.20f, 0.09f);
        Box(x1, y, wall - 0.36f, x2, y + 0.07f, wall);

        glColor3f(0.88f, 0.92f, 0.98f);
        for (int s = 0; s < 3; s++)
        {
            const float x = x1 + 0.28f + s * 0.47f;
            for (int p = 0; p < 4 - level; p++)
            {
                const float py = y + 0.07f + p * 0.055f;
                Tube(x, wall - 0.18f, py, 0.12f, py + 0.035f, 0.17f);
                Cap(x, py + 0.035f, wall - 0.18f, 0.17f);
            }
        }
    }

    glColor3f(0.80f, 0.62f, 0.20f);                         // ropes
    Box(x1 + 0.04f, 1.50f, wall - 0.36f, x1 + 0.08f, 2.70f, wall - 0.32f);
    Box(x2 - 0.08f, 1.50f, wall - 0.36f, x2 - 0.04f, 2.70f, wall - 0.32f);
}

void RestaurantKitchen::DrawBarrel(float x, float z) const
{
    const float f = KrustyKrabLayout::FLOOR_Y;

    glColor3f(0.55f, 0.27f, 0.10f);
    Tube(x, z, f, 0.25f, f + 0.45f, 0.31f);
    Tube(x, z, f + 0.45f, 0.31f, f + 0.90f, 0.25f);
    glColor3f(0.22f, 0.26f, 0.34f);
    Tube(x, z, f + 0.18f, 0.285f, f + 0.25f, 0.30f);
    Tube(x, z, f + 0.65f, 0.30f, f + 0.72f, 0.285f);
    glColor3f(0.68f, 0.40f, 0.16f);
    Cap(x, f + 0.90f, z, 0.25f);
}

void RestaurantKitchen::DrawChest() const
{
    const float f = KrustyKrabLayout::FLOOR_Y;

    glColor3f(0.14f, 0.46f, 0.52f);
    Box(-3.20f, f, -2.05f, -2.30f, f + 0.55f, -1.45f);
    glColor3f(0.18f, 0.56f, 0.62f);
    Box(-3.23f, f + 0.55f, -2.08f, -2.27f, f + 0.70f, -1.42f);
    glColor3f(0.08f, 0.22f, 0.28f);
    Box(-2.90f, f + 0.40f, -2.10f, -2.60f, f + 0.56f, -2.05f);
}

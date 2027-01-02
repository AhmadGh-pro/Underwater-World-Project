#include <math.h>

#include "RestaurantCollision.h"
#include "KrustyKrabLayout.h"

static const float RADIUS = 0.20f;   // player width
static const float BELOW  = 1.40f;   // body under the camera
static const float ABOVE  = 0.20f;   // head over the camera
static const float MIN_Y  = 0.45f;   // never under the ground
static const float TALL   = 6.20f;   // walls reach the roof
static const float OPEN_ANGLE = 60.0f;  // a door this open is passable

RestaurantCollision::RestaurantCollision() : enabled(true)
{
    const float z0 = -6.30f;                              // back
    const float z9 = KrustyKrabLayout::FRONT_GLASS_Z;     // front

    // ---- Outer walls ----
    AddBox(-7.85f, -7.65f, 0, TALL, z0, z9);              // left side
    AddBox( 7.65f,  7.85f, 0, TALL, z0, z9);              // right side

    AddBox(-7.85f, -1.35f, 0, TALL, z9 - 0.08f, z9 + 0.08f);   // front glass
    AddBox( 1.35f,  7.85f, 0, TALL, z9 - 0.08f, z9 + 0.08f);
    AddBox(-1.35f,  1.35f, 0, 2.90f, z9 - 0.08f, z9 + 0.08f,
           RestaurantDoors::MAIN);

    AddBox(-7.85f, -0.38f, 0, TALL, z0, -5.75f);          // back wall
    AddBox( 1.88f,  7.85f, 0, TALL, z0, -5.75f);
    AddBox(-0.38f,  1.88f, 2.40f, TALL, z0, -5.75f);
    AddBox(-0.38f,  1.88f, 0, 2.40f, z0, -5.75f, RestaurantDoors::BACK);

    // ---- Wall between the hall and the back rooms ----
    const float p1 = -1.15f, p2 = -0.97f;
    AddBox(-7.65f, -6.15f, 0, TALL, p1, p2);
    AddBox(-4.95f,  1.85f, 0, TALL, p1, p2);     // includes the hatch
    AddBox( 3.25f,  5.53f, 0, TALL, p1, p2);
    AddBox( 6.57f,  7.65f, 0, TALL, p1, p2);

    AddBox(-6.15f, -4.95f, 2.25f, TALL, p1, p2);          // above doors
    AddBox( 1.85f,  3.25f, 2.35f, TALL, p1, p2);
    AddBox( 5.53f,  6.57f, 2.18f, TALL, p1, p2);
    AddBox(-6.15f, -4.95f, 0, 2.25f, p1, p2, RestaurantDoors::OFFICE);
    AddBox( 1.85f,  3.25f, 0, 2.35f, p1, p2, RestaurantDoors::KITCHEN);
    AddBox( 5.53f,  6.57f, 0, 2.18f, p1, p2, RestaurantDoors::RESTROOM);

    // ---- Dividers between the back rooms ----
    AddBox(-3.54f, -3.36f, 0, TALL, -5.75f, -4.10f);
    AddBox(-3.54f, -3.36f, 0, TALL, -2.80f, -1.15f);
    AddBox(-3.54f, -3.36f, 2.24f, TALL, -4.10f, -2.80f);
    AddBox(-3.54f, -3.36f, 0, 2.24f, -4.10f, -2.80f,
           RestaurantDoors::KITCHEN_OFFICE);
    AddBox( 4.40f,  4.60f, 0, TALL, -5.75f, -1.15f);

    // ---- Support columns ----
    const float cz = KrustyKrabLayout::INTERIOR_POST_CENTER_Z;
    AddBox(-5.80f, -5.30f, 0, TALL, cz - 0.25f, cz + 0.25f);
    AddBox( 5.30f,  5.80f, 0, TALL, cz - 0.25f, cz + 0.25f);

    // ---- Cashier boat (narrows towards the bow) ----
    AddBox(-1.32f, 1.32f, 0, 2.5f, -0.97f, -0.41f);
    AddBox(-1.35f, 1.35f, 0, 2.5f, -0.41f,  1.37f);
    AddBox(-1.22f, 1.22f, 0, 2.5f,  1.37f,  2.30f);
    AddBox(-0.92f, 0.92f, 0, 2.5f,  2.30f,  3.14f);
    AddBox(-0.48f, 0.48f, 0, 2.5f,  3.14f,  3.70f);

    // ---- Tables and barrel stools ----
    const float tables[6][2] =
    {
        { -4.90f,  4.50f }, { -2.90f,  7.70f }, { -5.10f, 11.70f },
        {  5.00f,  4.40f }, {  3.00f,  8.20f }, {  5.10f, 11.80f }
    };
    for (int i = 0; i < 6; i++)
        AddCircle(tables[i][0], tables[i][1], 0.95f, 0, 1.05f);

    // { table, stool angle } exactly as the furniture draws them.
    const float stools[][2] =
    {
        { 0, 180 }, { 0, 0 }, { 1, 185 }, { 1, 345 }, { 1, 55 },
        { 2, 180 }, { 2, 30 }, { 3, 200 }, { 3, 350 },
        { 4, 180 }, { 4, 30 }, { 5, 180 }, { 5, 0 }
    };
    for (int i = 0; i < 13; i++)
    {
        const int t = (int)stools[i][0];
        const float a = stools[i][1] * 3.14159265f / 180.0f;
        AddCircle(tables[t][0] + cosf(a) * 0.90f,
                  tables[t][1] + sinf(a) * 0.90f, 0.30f, 0, 0.66f);
    }

    // ---- Fish customers ----
    const float seated[7][2] =
    {
        { -6.04f, 4.50f }, { -3.88f, 4.50f }, { -4.10f, 7.60f },
        { -2.31f, 8.54f }, {  1.98f, 8.20f }, {  3.88f, 8.71f },
        {  6.24f, 11.80f }
    };
    for (int i = 0; i < 7; i++)
        AddCircle(seated[i][0], seated[i][1], 0.40f, 0, 1.9f);

    AddBox(-1.75f, 1.75f, 0, 2.8f, 4.15f, 5.35f);         // big fish

    // ---- Kitchen ----
    AddBox(-1.40f,  0.45f, 0, 1.05f, -1.98f, -1.15f);     // fryer, stove
    AddBox( 2.20f,  3.50f, 0, 2.75f, -5.75f, -5.10f);     // cupboard
    AddBox(-3.05f, -0.80f, 0, 1.05f, -5.75f, -5.09f);     // sauce table
    AddBox(-3.23f, -2.27f, 0, 0.80f, -2.08f, -1.42f);     // chest
    AddCircle(3.95f, -1.65f, 0.32f, 0, 0.9f);             // barrels
    AddCircle(3.95f, -2.30f, 0.32f, 0, 0.9f);
    AddCircle(0.22f, -2.55f, 0.40f, 0, 1.9f);             // SpongeBob

    // ---- Office ----
    AddBox(-6.45f, -4.65f, 0, 1.05f, -4.78f, -3.92f);     // desk
    AddBox(-6.00f, -5.10f, 0, 2.50f, -5.75f, -4.78f);     // Mr. Krabs
    AddCircle(-6.45f, -3.00f, 0.38f, 0, 0.9f);            // chairs
    AddCircle(-4.65f, -3.00f, 0.38f, 0, 0.9f);

    // ---- Restroom ----
    AddBox(4.60f, 5.28f, 0, 1.10f, -3.10f, -2.10f);       // sink
    AddBox(4.60f, 5.58f, 0, 2.40f, -4.47f, -4.33f);       // stall front
    AddBox(6.82f, 7.65f, 0, 2.40f, -4.47f, -4.33f);
    AddBox(5.58f, 6.82f, 0, 1.95f, -4.46f, -4.34f,
           RestaurantDoors::STALL);
    AddCircle(6.20f, -5.20f, 0.35f, 0, 1.0f);             // toilet

    // ---- Road sign (world x = -5, z = 27) ----
    AddCircle(-5.0f, 27.0f - KrustyKrabLayout::WORLD_CENTER_Z,
              0.90f, 0, 4.0f);
}

void RestaurantCollision::AddBox(float x1, float x2, float y1, float y2,
                                 float z1, float z2, int door)
{
    const Box b = { x1, x2, y1, y2, z1, z2, door };
    boxes.push_back(b);
}

void RestaurantCollision::AddCircle(float x, float z, float radius,
                                    float y1, float y2)
{
    const Circle c = { x, z, radius, y1, y2 };
    circles.push_back(c);
}

static bool InBox(float x, float y, float z,
                  float x1, float x2, float y1, float y2,
                  float z1, float z2)
{
    return x > x1 - RADIUS && x < x2 + RADIUS &&
           z > z1 - RADIUS && z < z2 + RADIUS &&
           y + ABOVE > y1 && y - BELOW < y2;
}

// The curved roof is a thin shell over the building.
static bool InRoof(float x, float y, float z)
{
    const float t = (z - 4.29f) / 10.04f;
    if (x < -7.9f || x > 7.9f || t <= -1.0f || t >= 1.0f)
        return false;
    const float roofY = 3.20f + 2.45f * sqrtf(1.0f - t * t);
    return y > roofY - 0.25f && y < roofY + 0.35f;
}

bool RestaurantCollision::Blocked(float oldX, float oldY, float oldZ,
                                  float x, float y, float z,
                                  const RestaurantDoors& doors) const
{
    // A shape blocks only when we were outside it before, so
    // turning collision on inside an object never traps you.
    for (size_t i = 0; i < boxes.size(); i++)
    {
        const Box& b = boxes[i];
        if (b.door >= 0 &&
            fabsf(doors.Angle((RestaurantDoors::Name)b.door)) > OPEN_ANGLE)
            continue;
        if (InBox(x, y, z, b.x1, b.x2, b.y1, b.y2, b.z1, b.z2) &&
            !InBox(oldX, oldY, oldZ,
                   b.x1, b.x2, b.y1, b.y2, b.z1, b.z2))
            return true;
    }

    for (size_t i = 0; i < circles.size(); i++)
    {
        const Circle& c = circles[i];
        const float reach = c.radius + RADIUS;
        const float dx = x - c.x, dz = z - c.z;
        const float ox = oldX - c.x, oz = oldZ - c.z;
        const bool inNew = dx * dx + dz * dz < reach * reach &&
                           y + ABOVE > c.y1 && y - BELOW < c.y2;
        const bool inOld = ox * ox + oz * oz < reach * reach &&
                           oldY + ABOVE > c.y1 && oldY - BELOW < c.y2;
        if (inNew && !inOld)
            return true;
    }

    return InRoof(x, y, z) && !InRoof(oldX, oldY, oldZ);
}

void RestaurantCollision::Resolve(float oldX, float oldY, float oldZ,
                                  float& x, float& y, float& z,
                                  const RestaurantDoors& doors) const
{
    if (!enabled)
        return;

    // Move in small steps so nothing is jumped over, and try
    // each axis alone so the player slides along walls.
    const float dx = x - oldX, dy = y - oldY, dz = z - oldZ;
    const float length = sqrtf(dx * dx + dy * dy + dz * dz);
    const int steps = 1 + (int)(length / 0.08f);

    float px = oldX, py = oldY, pz = oldZ;

    for (int i = 0; i < steps; i++)
    {
        const float nx = px + dx / steps;
        if (!Blocked(px, py, pz, nx, py, pz, doors))
            px = nx;

        const float nz = pz + dz / steps;
        if (!Blocked(px, py, pz, px, py, nz, doors))
            pz = nz;

        const float ny = py + dy / steps;
        if (ny > MIN_Y && !Blocked(px, py, pz, px, ny, pz, doors))
            py = ny;
    }

    x = px;
    y = py;
    z = pz;
}

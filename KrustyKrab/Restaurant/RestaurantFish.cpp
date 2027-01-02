#include <windows.h>
#include <gl.h>
#include <glu.h>
#include <math.h>
#include <stdio.h>

#include "RestaurantFish.h"
#include "KrustyKrabLayout.h"

// ---- Big fish in front of the cashier ----
static const float BIG_X      = 0.0f;
static const float BIG_Z      = 4.75f;
static const float BIG_YAW    = 180.0f;   // facing the cashier
static const float BIG_HEIGHT = 2.80f;

// Standing heights of the seated fish:
// chocolate, boat, morty, bubble bass.
static const float SEAT_HEIGHT[] = { 1.80f, 1.90f, 1.60f, 1.60f };
// Distance from the table centre, so the body clears the rim.
static const float SEAT_DISTANCE[] = { 1.14f, 1.02f, 1.02f, 1.20f };

// One seated fish: table centre, stool angle (same values
// as RestaurantFurniture) and which fish it is.
struct Seat { float x, z, angle; int kind; };

// Four of the six tables; the other two stay empty.
static const Seat SEATS[] =
{
    { -4.90f,  4.50f, 180.0f, 0 },
    { -4.90f,  4.50f,   0.0f, 1 },
    { -2.90f,  7.70f, 185.0f, 3 },
    { -2.90f,  7.70f,  55.0f, 2 },
    {  3.00f,  8.20f, 180.0f, 1 },
    {  3.00f,  8.20f,  30.0f, 2 },
    {  5.10f, 11.80f,   0.0f, 0 }
};

// ---- Walkers: pearl, thin fish, orange fish ----
static const float STREET_START = -29.0f;
static const float STREET_END   =  61.0f;
static const float STREET_Y     =  0.05f;
static const float LANE_Z[]     = { 34.4f, 31.2f, 33.0f };   // world Z
static const float WALK_SPEED[] = { 1.50f, 1.70f, 1.10f };
static const float WALK_CYCLE[] = { 1.03f, 0.97f, 1.03f };   // seconds
static const float WALK_HEIGHT[] = { 2.60f, 1.90f, 1.60f };
static const float START_AT[]   = { 14.0f, 30.0f, 44.0f };   // spread out

// ---- Boat: same street, opposite direction ----
static const float BOAT_Z      = 36.6f;
static const float BOAT_SPEED  = 3.00f;
static const float BOAT_HEIGHT = 1.80f;

// Driver: where he sits, measured from the boat centre.
static const float DRIVER_FORWARD = -0.30f;   // towards the bow (-X)
static const float DRIVER_SIDE    = 0.36f;
static const float DRIVER_Y       = 0.48f;
static const float DRIVER_HEIGHT  = 1.50f;

// Propeller: centre of rotation, behind the boat (+X).
static const float PROP_BACK  = 1.221f * BOAT_HEIGHT;
static const float PROP_Y     = 0.2615f * BOAT_HEIGHT;
static const float PROP_SPEED = 720.0f;      // degrees per second

// Bubbles left behind the propeller.
static const int   BUBBLES     = 14;
static const float BUBBLE_LIFE = 1.60f;      // seconds

// At night only this walker stays out (the thin fish with
// the open mouth). 0 = pearl, 1 = thin fish, 2 = orange.
static const int NIGHT_WALKER = 1;

static const char* FOLDER = "models/Fish";

RestaurantFish::RestaurantFish() : time(0.0f)
{
}

bool RestaurantFish::Initialize()
{
    const char* seatedFiles[] =
        { "choc.mdl", "boat.mdl", "morty.mdl", "bass.mdl" };
    const char* walkerNames[] = { "pearl", "inc30", "inc70" };

    bool ok = bigFish.Load(FOLDER, "muscle.mdl");

    for (int i = 0; i < SEATED_KINDS; i++)
        ok = seated[i].Load(FOLDER, seatedFiles[i]) && ok;

    for (int w = 0; w < WALKERS; w++)
    {
        for (int f = 0; f < FRAMES; f++)
        {
            char file[32];
            sprintf(file, "%s_%02d.mdl", walkerNames[w], f);
            ok = walking[w][f].Load(FOLDER, file) && ok;
        }
    }

    ok = boat.Load("models/Street", "boat.mdl") && ok;

    ok = propeller.Load("models/Street", "propeller.mdl") && ok;

    ok = driver.Load(FOLDER, "driver.mdl") && ok;

    return ok;
}

void RestaurantFish::Update(float deltaTime)
{
    time += deltaTime;
}

void RestaurantFish::DrawCustomers() const
{
    bigFish.Draw(BIG_X, KrustyKrabLayout::FLOOR_Y, BIG_Z,
                 BIG_YAW, BIG_HEIGHT);

    const float TO_RADIANS = 3.14159265f / 180.0f;
    const int count = sizeof(SEATS) / sizeof(SEATS[0]);

    for (int i = 0; i < count; i++)
    {
        const Seat& s = SEATS[i];
        const float dx = cosf(s.angle * TO_RADIANS);
        const float dz = sinf(s.angle * TO_RADIANS);

        // Turn the fish so it looks at the table.
        const float yaw = atan2f(-dx, -dz) / TO_RADIANS;

        seated[s.kind].Draw(s.x + dx * SEAT_DISTANCE[s.kind],
                            KrustyKrabLayout::FLOOR_Y,
                            s.z + dz * SEAT_DISTANCE[s.kind],
                            yaw, SEAT_HEIGHT[s.kind]);
    }
}

void RestaurantFish::DrawStreet() const
{
    const float length = STREET_END - STREET_START;

    // Night is when the world light is weak (as in the lamps).
    float diffuse[4];
    glGetLightfv(GL_LIGHT1, GL_DIFFUSE, diffuse);
    const bool night = diffuse[0] < 0.5f;

    for (int w = 0; w < WALKERS; w++)
    {
        if (night && w != NIGHT_WALKER)
            continue;

        // Walk from the start to the end, then begin again.
        const float x = STREET_START +
            fmodf(START_AT[w] + time * WALK_SPEED[w], length);

        const int frame =
            (int)(time / WALK_CYCLE[w] * FRAMES) % FRAMES;

        walking[w][frame].Draw(x, STREET_Y, LANE_Z[w],
                               90.0f, WALK_HEIGHT[w]);   // facing +X
    }

    // The boat goes from the end to the start (-X).
    DrawBoat(STREET_END - fmodf(time * BOAT_SPEED, length));
}

void RestaurantFish::DrawBoat(float x) const
{
    boat.Draw(x, STREET_Y, BOAT_Z, -90.0f, BOAT_HEIGHT);

    // The driver behind the steering wheel.
    driver.Draw(x - DRIVER_FORWARD, STREET_Y + DRIVER_Y,
                      BOAT_Z + DRIVER_SIDE, -90.0f, DRIVER_HEIGHT);

    // Spin around the boat's own axis (X).
    glPushMatrix();
    glTranslatef(x + PROP_BACK, STREET_Y + PROP_Y, BOAT_Z);
    glRotatef(fmodf(time * PROP_SPEED, 360.0f), 1.0f, 0.0f, 0.0f);
    propeller.Draw(0.0f, 0.0f, 0.0f, -90.0f, BOAT_HEIGHT);
    glPopMatrix();

    DrawBoatBubbles(x);
}

void RestaurantFish::DrawBoatBubbles(float x) const
{
    static GLUquadric* sphere = gluNewQuadric();

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT |
                 GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    for (int i = 0; i < BUBBLES; i++)
    {
        // Each bubble is born at the propeller, then rises,
        // grows and fades while the boat moves away.
        const float age =
            fmodf(time + i * BUBBLE_LIFE / BUBBLES, BUBBLE_LIFE);
        const float part = age / BUBBLE_LIFE;    // 0 to 1

        glPushMatrix();
        glTranslatef(
            x + PROP_BACK + 0.1f + BOAT_SPEED * age,
            STREET_Y + PROP_Y + 0.45f * age + 0.10f * sinf(i * 2.4f),
            BOAT_Z + 0.22f * part * sinf(i * 4.1f + age * 5.0f));

        glColor4f(0.80f, 0.95f, 1.0f, 0.55f * (1.0f - part));
        gluSphere(sphere, 0.04f + 0.05f * part, 10, 8);
        glPopMatrix();
    }

    glPopAttrib();
}

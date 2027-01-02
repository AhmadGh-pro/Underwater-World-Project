#include <math.h>
#include "Vehicles.h"
#include "Shapes.h"
#include "MarinaLayout.h"

using namespace MarinaLayout;
static const float PI = 3.14159265f;

Vehicle::Vehicle() : x(0), z(0), yaw(0), time(0) {}

void Vehicle::Update(float deltaTime) { time += deltaTime; }

void Vehicle::Draw() const
{
    glPushMatrix();
    // Buoyancy: bob and roll gently with the waves.
    glTranslatef(x, WATER_Y + 0.06f * sinf(time * 1.8f + x), z);
    glRotatef(yaw, 0, 1, 0);
    glRotatef(3.0f * sinf(time * 1.3f + z), 1, 0, 0);
    DrawBody();
    glPopMatrix();
}

CruisingVehicle::CruisingVehicle(float cx, float cz, float rx, float rz,
                                 float s)
    : centerX(cx), centerZ(cz), radiusX(rx), radiusZ(rz), speed(s), angle(0)
{
    x = cx + rx;
    z = cz;
}

void CruisingVehicle::Update(float deltaTime)
{
    Vehicle::Update(deltaTime);
    angle += speed * deltaTime;
    x = centerX + cosf(angle) * radiusX;
    z = centerZ + sinf(angle) * radiusZ;
    // Face the direction of travel.
    yaw = atan2f(-cosf(angle) * radiusZ, -sinf(angle) * radiusX) * 180 / PI;
}

// A hull with a pointed bow, made of quads.
static void Hull(float length, float width, float height)
{
    const float h = length * 0.5f, w = width * 0.5f;
    const float top[5][3] = { { -h, height, -w }, { h * 0.4f, height, -w },
        { h, height, 0 }, { h * 0.4f, height, w }, { -h, height, w } };
    float low[5][3];
    for (int i = 0; i < 5; i++)
    {
        low[i][0] = top[i][0] * 0.85f;
        low[i][1] = -0.15f;
        low[i][2] = top[i][2] * 0.65f;
    }
    for (int i = 0; i < 5; i++)
    {
        const int j = (i + 1) % 5;
        Shapes::Quad(top[i], top[j], low[j], low[i]);
    }
    glBegin(GL_POLYGON);                       // deck
    glNormal3f(0, 1, 0);
    for (int i = 4; i >= 0; i--)
        glVertex3f(top[i][0], height - 0.12f, top[i][2]);
    glEnd();
}

MotorBoat::MotorBoat() : CruisingVehicle(20.0f, 10.5f, 5.5f, 4.5f, 0.45f) {}

void MotorBoat::DrawBody() const
{
    glColor3f(0.85f, 0.15f, 0.12f);
    Hull(3.6f, 1.6f, 0.55f);
    glColor3f(0.95f, 0.95f, 0.9f);
    Shapes::Box(-1.0f, 0.1f, 0.43f, 1.25f, -0.55f, 0.55f);     // cabin
    glColor3f(0.2f, 0.45f, 0.7f);
    Shapes::Box(0.1f, 0.14f, 0.85f, 1.15f, -0.45f, 0.45f);     // window
    Shapes::Box(-1.15f, 0.25f, 1.25f, 1.35f, -0.65f, 0.65f);   // roof
    glColor3f(0.2f, 0.2f, 0.22f);
    Shapes::Box(-2.05f, -1.75f, 0.0f, 0.6f, -0.15f, 0.15f);    // engine
    glPushMatrix();                                            // propeller
    glTranslatef(-2.1f, 0.05f, 0);
    glRotatef(time * 700.0f, 1, 0, 0);
    Shapes::Box(-0.04f, 0.04f, -0.35f, 0.35f, -0.06f, 0.06f);
    Shapes::Box(-0.04f, 0.04f, -0.06f, 0.06f, -0.35f, 0.35f);
    glPopMatrix();
}

PufferBoat::PufferBoat()
    : CruisingVehicle(19.0f, -10.5f, 4.5f, 4.0f, 0.35f) {}

void PufferBoat::DrawBody() const
{
    glColor3f(0.95f, 0.72f, 0.25f);
    Shapes::Ellipsoid(0, 0.65f, 0, 1.25f, 0.95f, 0.95f);
    glColor3f(0.75f, 0.45f, 0.15f);
    for (int i = 0; i < 26; i++)                               // spikes
    {
        const float a = i * 2.4f, b = -0.2f + 1.4f * (i % 7) / 6.0f;
        glPushMatrix();
        glTranslatef(1.2f * cosf(b) * cosf(a), 0.65f + 0.92f * sinf(b),
                     0.92f * cosf(b) * sinf(a));
        Shapes::Cylinder(0, 0, 0, 0.07f, 0.0f, 0.24f, 6);
        glPopMatrix();
    }
    for (int side = -1; side <= 1; side += 2)
    {
        glColor3f(1, 1, 1);
        Shapes::Ellipsoid(0.95f, 1.0f, side * 0.48f, 0.22f, 0.26f, 0.22f);
        glColor3f(0.05f, 0.05f, 0.08f);
        Shapes::Ellipsoid(1.14f, 1.02f, side * 0.5f, 0.08f, 0.1f, 0.08f);
        glColor3f(0.9f, 0.55f, 0.2f);                          // fins
        glPushMatrix();
        glTranslatef(0, 0.6f, side * 1.05f);
        glRotatef(side * 25.0f * sinf(time * 5.0f), 0, 1, 0);
        Shapes::Ellipsoid(-0.2f, 0, 0, 0.5f, 0.28f, 0.07f);
        glPopMatrix();
    }
    glColor3f(0.9f, 0.55f, 0.2f);                              // tail
    glPushMatrix();
    glTranslatef(-1.2f, 0.65f, 0);
    glRotatef(30.0f * sinf(time * 4.0f), 0, 1, 0);
    Shapes::Ellipsoid(-0.35f, 0, 0, 0.4f, 0.55f, 0.07f);
    glPopMatrix();
}

SailBoat::SailBoat()
{
    x = 17.5f;
    z = -2.6f;
}

void SailBoat::DrawBody() const
{
    glColor3f(0.35f, 0.55f, 0.75f);
    Hull(3.8f, 1.5f, 0.6f);
    glColor3f(0.5f, 0.32f, 0.16f);
    Shapes::Cylinder(0.1f, 0.45f, 0, 0.08f, 0.06f, 3.8f, 10);  // mast
    // Sail that waves in the current.
    glColor3f(0.97f, 0.94f, 0.82f);
    for (int i = 0; i < 12; i++)
    {
        const float a = i / 12.0f, b = (i + 1) / 12.0f;
        const float za = 0.18f * sinf(time * 3 + a * 5) * a;
        const float zb = 0.18f * sinf(time * 3 + b * 5) * b;
        const float p0[3] = { 0.05f - 1.6f * a, 1.0f, za };
        const float p1[3] = { 0.05f - 1.6f * b, 1.0f, zb };
        const float p2[3] = { 0.05f, 3.7f - 2.7f * b, zb * 0.3f };
        const float p3[3] = { 0.05f, 3.7f - 2.7f * a, za * 0.3f };
        Shapes::Quad(p0, p1, p2, p3);
    }
}

// ---------------- Submarine ----------------

// Radius factor along the hull (u from -1 to 1).
static float Profile(float u)
{
    const float v = 1.0f - u * u * u * u;
    return v > 0 ? sqrtf(v) : 0.0f;
}

static bool IsHatch(float dx, float angle, float radius)
{
    const float y = SUB_Y + radius * sinf(angle);
    return fabsf(dx) < 0.85f && cosf(angle) < -0.4f && y > 0.4f && y < 2.65f;
}

void Submarine::DrawShell(float scale, bool hatchOnly, bool inside) const
{
    const int along = 28, around = 40;
    glBegin(GL_QUADS);
    for (int i = 0; i < along; i++)
    {
        const float u[2] = { -1 + 2.0f * i / along, -1 + 2.0f * (i + 1) / along };
        for (int j = 0; j < around; j++)
        {
            const float a[2] = { 2 * PI * j / around, 2 * PI * (j + 1) / around };
            const float midX = (u[0] + u[1]) * 0.5f * SUB_HALF_LENGTH;
            if (IsHatch(midX, (a[0] + a[1]) * 0.5f, SUB_RADIUS) != hatchOnly)
                continue;
            const int order[4][2] = { {0,0}, {1,0}, {1,1}, {0,1} };
            for (int k = 0; k < 4; k++)
            {
                const float uu = u[order[k][0]], aa = a[order[k][1]];
                const float r = Profile(uu) * SUB_RADIUS * scale;
                const float sign = inside ? -1.0f : 1.0f;
                glNormal3f(sign * uu * uu * uu, sign * sinf(aa),
                           sign * cosf(aa));
                glVertex3f(SUB_X + uu * SUB_HALF_LENGTH * scale,
                           SUB_Y + r * sinf(aa), SUB_Z + r * cosf(aa));
            }
        }
    }
    glEnd();
}

void Submarine::DrawInterior() const
{
    glColor3f(0.35f, 0.37f, 0.4f);                             // floor
    Shapes::Box(SUB_X - 2.4f, SUB_X + 2.4f, 0.5f, 0.6f,
                SUB_Z - 1.0f, SUB_Z + 1.0f);
    glColor3f(0.2f, 0.25f, 0.3f);                              // console
    Shapes::Box(SUB_X + 1.9f, SUB_X + 2.35f, 0.6f, 1.25f,
                SUB_Z - 0.85f, SUB_Z + 0.85f);
    for (int i = 0; i < 12; i++)                               // lights
    {
        const bool on = sinf(time * 3 + i * 1.7f) > 0;
        glColor3f((i % 3 == 0) && on ? 1.0f : 0.2f,
                  (i % 3 == 1) && on ? 1.0f : 0.2f,
                  (i % 3 == 2) && on ? 1.0f : 0.25f);
        Shapes::Ellipsoid(SUB_X + 2.0f + 0.2f * (i % 2), 1.28f,
                          SUB_Z - 0.75f + i * 0.135f, 0.05f, 0.04f, 0.05f, 8, 6);
    }
    glColor3f(0.55f, 0.35f, 0.15f);                            // wheel
    glPushMatrix();
    glTranslatef(SUB_X + 1.75f, 1.35f, SUB_Z);
    glRotatef(90, 0, 1, 0);
    glRotatef(20 * sinf(time), 0, 0, 1);
    Shapes::Torus(0, 0, 0, 0.32f, 0.04f);
    Shapes::Box(-0.35f, 0.35f, -0.03f, 0.03f, -0.03f, 0.03f);
    Shapes::Box(-0.03f, 0.03f, -0.35f, 0.35f, -0.03f, 0.03f);
    glPopMatrix();
    for (int i = 0; i < 2; i++)                                // seats
    {
        const float sx = SUB_X - 1.9f + i * 0.75f;
        glColor3f(0.65f, 0.15f, 0.15f);
        Shapes::Box(sx, sx + 0.55f, 0.6f, 1.0f, SUB_Z + 0.35f, SUB_Z + 0.9f);
        Shapes::Box(sx, sx + 0.55f, 1.0f, 1.7f, SUB_Z + 0.75f, SUB_Z + 0.9f);
    }
    glColor3f(0.8f, 0.2f, 0.15f);                              // air tanks
    for (int i = 0; i < 3; i++)
        Shapes::Cylinder(SUB_X - 2.2f, 0.6f, SUB_Z - 0.7f + 0.35f * i,
                         0.14f, 0.14f, 1.5f, 10);
}

void Submarine::Draw(float hatchAngle) const
{
    glColor3f(0.98f, 0.8f, 0.08f);
    DrawShell(1.0f, false, false);
    glColor3f(0.55f, 0.6f, 0.62f);
    DrawShell(0.96f, false, true);
    DrawInterior();

    // The hatch turns up around its top edge.
    const float hy = 2.6f, hz = SUB_Z - 1.05f;
    glPushMatrix();
    glTranslatef(0, hy, hz);
    glRotatef(hatchAngle, 1, 0, 0);
    glTranslatef(0, -hy, -hz);
    glColor3f(0.9f, 0.55f, 0.08f);
    DrawShell(1.0f, true, false);
    glPopMatrix();

    // Conning tower, periscope and tail.
    glColor3f(0.95f, 0.7f, 0.05f);
    Shapes::Cylinder(SUB_X, 2.95f, SUB_Z, 0.75f, 0.6f, 3.8f);
    glColor3f(0.4f, 0.42f, 0.45f);
    Shapes::Cylinder(SUB_X + 0.2f, 3.8f, SUB_Z, 0.08f, 0.08f, 4.5f, 8);
    Shapes::Box(SUB_X + 0.15f, SUB_X + 0.55f, 4.4f, 4.58f,
                SUB_Z - 0.09f, SUB_Z + 0.09f);
    const float tail = SUB_X - SUB_HALF_LENGTH;
    glColor3f(0.9f, 0.45f, 0.05f);
    Shapes::Box(tail - 0.2f, tail + 0.7f, SUB_Y - 1.2f, SUB_Y + 1.2f,
                SUB_Z - 0.05f, SUB_Z + 0.05f);
    glPushMatrix();
    glTranslatef(tail - 0.35f, SUB_Y, SUB_Z);
    glRotatef(time * 120.0f, 1, 0, 0);
    Shapes::Box(-0.05f, 0.05f, -0.7f, 0.7f, -0.12f, 0.12f);
    Shapes::Box(-0.05f, 0.05f, -0.12f, 0.12f, -0.7f, 0.7f);
    glPopMatrix();
    glColor3f(0.5f, 0.35f, 0.15f);                             // gangway
    Shapes::Box(SUB_X - 0.8f, SUB_X + 0.8f, 0.46f, 0.56f,
                PIER_HALF, SUB_Z - 0.9f);

    // Brass rings around the portholes.
    glColor3f(0.7f, 0.55f, 0.2f);
    for (int i = -1; i <= 1; i += 2)
        for (int side = -1; side <= 1; side += 2)
            Shapes::Torus(SUB_X + i * 1.6f, 1.75f,
                          SUB_Z + side * 1.47f, 0.38f, 0.07f);
}

void Submarine::DrawGlass() const
{
    glColor4f(0.6f, 0.9f, 1.0f, 0.45f);
    for (int i = -1; i <= 1; i += 2)
        for (int side = -1; side <= 1; side += 2)
            Shapes::Ellipsoid(SUB_X + i * 1.6f, 1.75f, SUB_Z + side * 1.45f,
                              0.36f, 0.36f, 0.09f);
}

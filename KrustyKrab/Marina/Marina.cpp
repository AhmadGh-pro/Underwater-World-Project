#include <math.h>
#include <windows.h>
#include <mmsystem.h>

#include "Marina.h"
#include "MarinaLayout.h"
#include "Shapes.h"
#include "../texture.h"
#include "../Restaurant/LitSurface.h"

#pragma comment(lib, "winmm.lib")

using namespace MarinaLayout;
static const float PI = 3.14159265f;
static const float LIGHTHOUSE_X = 25.5f, LIGHTHOUSE_Z = -15.5f;

static void Mci(const char* command) { mciSendStringA(command, NULL, 0, NULL); }

Marina::Marina()
    : woodTexture(-1), pillarTexture(-1), metalTexture(-1), doorTexture(-1),
      asphaltTexture(-1), staticList(0), time(0), curtain(0), soundTimer(0),
      collisionOn(true), lampOn(true), curtainsClosed(false),
      soundPlaying(false)
{
    const float spots[BUOYS][2] = { { 14.0f, 6.0f }, { 20.0f, 6.0f },
        { 26.0f, 10.5f }, { 14.5f, -7.0f }, { 23.5f, -10.5f }, { 26.0f, 2.0f } };
    for (int i = 0; i < BUOYS; i++)
    {
        const Floater f = { spots[i][0], spots[i][1], 0, 0,
                            spots[i][0], spots[i][1] };
        buoys[i] = f;
    }
    const Floater b = { 7.0f, 4.0f, 0, 0, 7.0f, 4.0f };
    ball = b;
    BuildCollision();
}

Marina::~Marina()
{
    Mci("close portmusic");
    Mci("close porthorn");
}

bool Marina::Initialize()
{
    woodTexture = LoadTexture((char*)"Textures\\restorant body\\roofWood.bmp");
    pillarTexture = LoadTexture((char*)"Textures\\restorant body\\woodpilars.bmp");
    metalTexture = LoadTexture((char*)"Textures\\restorant body\\metalwall.bmp");
    doorTexture = LoadTexture((char*)"Textures\\restorant body\\door.bmp");
    asphaltTexture = LoadTexture((char*)"Textures\\seabed\\asphalt.bmp");

    Mci("open \"sounds\\island.mp3\" type mpegvideo alias portmusic");
    Mci("open \"sounds\\boat.mp3\" type mpegvideo alias porthorn");
    Mci("setaudio portmusic volume to 350");
    Mci("setaudio porthorn volume to 600");

    staticList = 0;
    return woodTexture >= 0 && pillarTexture >= 0 && metalTexture >= 0 &&
           doorTexture >= 0 && asphaltTexture >= 0;
}

// ---------------- Movement and physics ----------------

// Friction, movement and bouncing inside a rectangle.
static void Move(float& x, float& z, float& vx, float& vz, float dt,
                 float x1, float x2, float z1, float z2)
{
    x += vx * dt;
    z += vz * dt;
    const float friction = 1.0f - 1.2f * dt;
    vx *= friction;
    vz *= friction;
    if (x < x1) { x = x1; vx = fabsf(vx); }
    if (x > x2) { x = x2; vx = -fabsf(vx); }
    if (z < z1) { z = z1; vz = fabsf(vz); }
    if (z > z2) { z = z2; vz = -fabsf(vz); }
}

// Pushes (x, z) away from a solid circle.
static void Push(float& x, float& z, float& vx, float& vz,
                 float cx, float cz, float reach, float strength)
{
    const float dx = x - cx, dz = z - cz;
    const float d = sqrtf(dx * dx + dz * dz);
    if (d < reach && d > 0.001f)
    {
        x = cx + dx / d * reach;
        z = cz + dz / d * reach;
        vx = dx / d * strength;
        vz = dz / d * strength;
    }
}

void Marina::Update(float deltaTime)
{
    time += deltaTime;
    motorBoat.Update(deltaTime);
    pufferBoat.Update(deltaTime);
    sailBoat.Update(deltaTime);
    submarine.Update(deltaTime);
    officeDoor.Update(deltaTime);
    hatch.Update(deltaTime);

    const float target = curtainsClosed ? 1.0f : 0.0f;
    curtain += (target - curtain) * (deltaTime * 4.0f);

    // Buoys: boats hit them, then their chain pulls them back.
    for (int i = 0; i < BUOYS; i++)
    {
        Floater& b = buoys[i];
        b.vx += (b.homeX - b.x) * 1.5f * deltaTime;
        b.vz += (b.homeZ - b.z) * 1.5f * deltaTime;
        Push(b.x, b.z, b.vx, b.vz, motorBoat.X(), motorBoat.Z(), 1.6f, 3.0f);
        Push(b.x, b.z, b.vx, b.vz, pufferBoat.X(), pufferBoat.Z(), 1.6f, 3.0f);
        Move(b.x, b.z, b.vx, b.vz, deltaTime, WATER_X1 + 0.4f,
             WATER_X2 - 0.4f, WATER_Z1 + 0.4f, WATER_Z2 - 0.4f);
    }

    // The beach ball rolls on the dock and bounces off the office.
    Move(ball.x, ball.z, ball.vx, ball.vz, deltaTime,
         0.6f, WATER_X1 - 0.9f, -5.4f, 10.0f);
}

void Marina::Interact(float x, float z)
{
    const float lx = x - ORIGIN_X, lz = z - ORIGIN_Z;
    float dx = lx - OFFICE_DOOR_X, dz = lz - OFFICE_Z2;
    if (dx * dx + dz * dz < 9.0f)
        officeDoor.Toggle();
    dx = lx - SUB_X;
    dz = lz - (SUB_Z - 1.3f);
    if (dx * dx + dz * dz < 9.0f)
        hatch.Toggle();
}

void Marina::UpdatePlayer(float x, float y, float z)
{
    const float lx = x - ORIGIN_X, lz = z - ORIGIN_Z;

    if (y < 2.6f)
        Push(ball.x, ball.z, ball.vx, ball.vz, lx, lz, 0.75f, 5.0f);

    // Sound changes with the place.
    const bool inPort = lx > -3.0f && lx < 32.0f && fabsf(lz) < 20.0f;
    if (inPort != soundPlaying)
    {
        soundPlaying = inPort;
        Mci(inPort ? "play portmusic from 0 repeat" : "stop portmusic");
        soundTimer = time + 2.0f;
    }
    if (inPort && time > soundTimer)
    {
        Mci("play porthorn from 0");
        soundTimer = time + 11.0f;
    }
}

// ---------------- Collision ----------------

void Marina::AddBox(float x1, float x2, float y2, float z1, float z2, int door)
{
    const Box b = { x1, x2, y2, z1, z2, door };
    boxes.push_back(b);
}

void Marina::BuildCollision()
{
    const float rail = 1.2f, tall = OFFICE_H + 0.6f;

    // Water: everything except the pier and the submarine.
    AddBox(WATER_X1, WATER_X2, rail, WATER_Z1, -PIER_HALF);
    AddBox(PIER_X2, WATER_X2, rail, -PIER_HALF, PIER_HALF);
    AddBox(WATER_X1, SUB_X - 3.0f, rail, PIER_HALF, 4.7f);
    AddBox(SUB_X + 3.0f, WATER_X2, rail, PIER_HALF, 4.7f);
    AddBox(WATER_X1, WATER_X2, rail, 4.7f, WATER_Z2);

    // Submarine hull with its hatch.
    AddBox(15.0f, 17.25f, 3.0f, PIER_HALF, 2.1f);
    AddBox(18.75f, 21.0f, 3.0f, PIER_HALF, 2.1f);
    AddBox(17.25f, 18.75f, 3.0f, PIER_HALF, 2.1f, HATCH);
    AddBox(15.0f, 21.0f, 3.0f, 4.2f, 4.7f);
    AddBox(15.0f, 15.8f, 3.0f, 2.1f, 4.2f);
    AddBox(20.2f, 21.0f, 3.0f, 2.1f, 4.2f);

    // Office walls and door.
    const float d1 = OFFICE_DOOR_X - OFFICE_DOOR_HALF;
    const float d2 = OFFICE_DOOR_X + OFFICE_DOOR_HALF;
    AddBox(OFFICE_X1, OFFICE_X1 + 0.2f, tall, OFFICE_Z1, OFFICE_Z2);
    AddBox(OFFICE_X2 - 0.2f, OFFICE_X2, tall, OFFICE_Z1, OFFICE_Z2);
    AddBox(OFFICE_X1, OFFICE_X2, tall, OFFICE_Z1, OFFICE_Z1 + 0.2f);
    AddBox(OFFICE_X1, d1, tall, OFFICE_Z2 - 0.2f, OFFICE_Z2);
    AddBox(d2, OFFICE_X2, tall, OFFICE_Z2 - 0.2f, OFFICE_Z2);
    AddBox(d1, d2, tall, OFFICE_Z2 - 0.2f, OFFICE_Z2, OFFICE_DOOR);

    AddBox(4.2f, 6.6f, 1.6f, -12.4f, -11.4f);          // desk
    AddBox(8.2f, 10.8f, 2.6f, -13.8f, -13.0f);         // shelves
    AddBox(8.0f, 10.0f, 5.0f, 11.0f, 13.0f);           // crane base
    AddBox(1.0f, 3.2f, 1.6f, 12.0f, 14.2f);            // crates
    AddBox(-0.3f, 0.3f, 5.0f, -4.8f, -4.2f);           // entrance posts
    AddBox(-0.3f, 0.3f, 5.0f, 4.2f, 4.8f);
}

// Same idea as the restaurant: block only when entering.
static bool Inside(float x, float z, float x1, float x2, float z1, float z2)
{
    const float r = 0.2f;
    return x > x1 - r && x < x2 + r && z > z1 - r && z < z2 + r;
}

bool Marina::Blocked(float ox, float oz, float x, float y, float z) const
{
    for (size_t i = 0; i < boxes.size(); i++)
    {
        const Box& b = boxes[i];
        if (b.door == OFFICE_DOOR && officeDoor.Angle() > 60.0f) continue;
        if (b.door == HATCH && hatch.Angle() > 60.0f) continue;
        if (y - 1.4f >= b.y2) continue;                // flying above
        if (Inside(x, z, b.x1, b.x2, b.z1, b.z2) &&
            !Inside(ox, oz, b.x1, b.x2, b.z1, b.z2))
            return true;
    }
    return false;
}

void Marina::Collide(float oldX, float oldY, float oldZ,
                     float& x, float& y, float& z) const
{
    if (!collisionOn)
        return;
    const float ox = oldX - ORIGIN_X, oz = oldZ - ORIGIN_Z;
    const float dx = x - oldX, dz = z - oldZ;
    const int steps = 1 + (int)(sqrtf(dx * dx + dz * dz) / 0.08f);
    float px = ox, pz = oz;

    // Small steps, one axis at a time, so you slide along walls.
    for (int i = 0; i < steps; i++)
    {
        if (!Blocked(px, pz, px + dx / steps, y, pz)) px += dx / steps;
        if (!Blocked(px, pz, px, y, pz + dz / steps)) pz += dz / steps;
    }
    x = px + ORIGIN_X;
    z = pz + ORIGIN_Z;

    // Do not sink through a roof or a deck from above.
    if (y < oldY && Blocked(px + 100.0f, pz, px, y, pz))
        y = oldY;
}

// ---------------- Drawing helpers ----------------

static void Floor(float x1, float x2, float z1, float z2, float y, float tile)
{
    const float p0[5] = { x1, y, z2, x1 / tile, z2 / tile };
    const float p1[5] = { x2, y, z2, x2 / tile, z2 / tile };
    const float p2[5] = { x2, y, z1, x2 / tile, z1 / tile };
    const float p3[5] = { x1, y, z1, x1 / tile, z1 / tile };
    glNormal3f(0, 1, 0);
    DrawLitSurface(p0, p1, p2, p3, (int)(x2 - x1) + 1, (int)(z2 - z1) + 1);
}

static void Texture(int id)
{
    if (id < 0) { glDisable(GL_TEXTURE_2D); return; }
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, id);
}

// The word PORT built from small bars on a 3 x 5 grid.
static void PortLetters()
{
    const char* letters[4][5] = {
        { "111", "101", "111", "100", "100" },
        { "111", "101", "101", "101", "111" },
        { "111", "101", "110", "101", "101" },
        { "111", "010", "010", "010", "010" } };
    for (int l = 0; l < 4; l++)
        for (int r = 0; r < 5; r++)
            for (int c = 0; c < 3; c++)
                if (letters[l][r][c] == '1')
                {
                    const float z = -1.8f + l * 1.0f + c * 0.22f;
                    const float y = 5.0f - r * 0.2f;
                    Shapes::Box(-0.25f, -0.15f, y - 0.2f, y, z, z + 0.22f);
                }
}

void Marina::DrawStatic() const
{
    // Street extension from the team street to the port.
    glColor3f(1, 1, 1);
    Texture(asphaltTexture);
    Floor(STREET_FROM_X - ORIGIN_X, 0.0f, -4.0f, 4.0f, 0.06f, 12.0f);

    // Wooden dock and pier.
    Texture(woodTexture);
    Floor(0.0f, WATER_X1 - 0.5f, -17.0f, 17.0f, 0.06f, 4.0f);
    Shapes::Box(WATER_X1 - 0.5f, PIER_X2, 0.4f, 0.56f,
                -PIER_HALF, PIER_HALF, 3.0f);
    Texture(pillarTexture);
    for (float x = WATER_X1 + 0.5f; x <= PIER_X2; x += 2.3f)
        for (int side = -1; side <= 1; side += 2)
            Shapes::Cylinder(x, 0.0f, side * PIER_HALF, 0.16f, 0.14f, 1.15f, 10);

    // Stone border around the basin.
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.55f, 0.52f, 0.47f);
    const float a = 0.5f, h = 0.5f;
    Shapes::Box(WATER_X1 - a, WATER_X1, 0, h, WATER_Z1 - a, -PIER_HALF);
    Shapes::Box(WATER_X1 - a, WATER_X1, 0, h, PIER_HALF, WATER_Z2 + a);
    Shapes::Box(WATER_X2, WATER_X2 + a, 0, h, WATER_Z1 - a, WATER_Z2 + a);
    Shapes::Box(WATER_X1, WATER_X2, 0, h, WATER_Z1 - a, WATER_Z1);
    Shapes::Box(WATER_X1, WATER_X2, 0, h, WATER_Z2, WATER_Z2 + a);

    // Entrance arch with the sign.
    Texture(pillarTexture);
    glColor3f(1, 1, 1);
    Shapes::Box(-0.3f, 0.3f, 0, 5.2f, -4.8f, -4.2f);
    Shapes::Box(-0.3f, 0.3f, 0, 5.2f, 4.2f, 4.8f);
    Texture(woodTexture);
    Shapes::Box(-0.15f, 0.15f, 3.8f, 5.2f, -4.2f, 4.2f);
    glDisable(GL_TEXTURE_2D);
    glColor3f(1.0f, 0.85f, 0.2f);
    PortLetters();

    // Crates and barrels.
    Texture(woodTexture);
    glColor3f(0.9f, 0.75f, 0.55f);
    Shapes::Box(1.0f, 2.2f, 0, 1.2f, 12.0f, 13.2f, 1.2f);
    Shapes::Box(2.2f, 3.2f, 0, 1.0f, 12.6f, 13.6f, 1.0f);
    Shapes::Box(1.2f, 2.0f, 1.2f, 2.0f, 12.2f, 13.0f, 0.8f);
    for (int i = 0; i < 2; i++)
        Shapes::Cylinder(1.6f + i * 0.9f, 0, 13.8f, 0.4f, 0.4f, 1.1f);

    // Crane tower.
    Texture(metalTexture);
    glColor3f(0.9f, 0.75f, 0.2f);
    Shapes::Box(8.0f, 10.0f, 0, 0.5f, 11.0f, 13.0f);
    Shapes::Box(8.7f, 9.3f, 0.5f, 5.0f, 11.7f, 12.3f);

    // Lighthouse: rock, striped tower and lamp roof.
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.4f, 0.37f, 0.33f);
    Shapes::Ellipsoid(LIGHTHOUSE_X, 0.2f, LIGHTHOUSE_Z, 2.1f, 0.9f, 2.1f);
    for (int i = 0; i < 6; i++)
    {
        if (i % 2) glColor3f(0.95f, 0.95f, 0.92f);
        else       glColor3f(0.85f, 0.12f, 0.1f);
        Shapes::Cylinder(LIGHTHOUSE_X, 0.8f + i, LIGHTHOUSE_Z,
                         1.2f - i * 0.1f, 1.1f - i * 0.1f, 1.8f + i, 20);
    }
    glColor3f(0.2f, 0.2f, 0.25f);
    Shapes::Cylinder(LIGHTHOUSE_X, 6.8f, LIGHTHOUSE_Z, 0.9f, 0.9f, 7.0f);
    Shapes::Cylinder(LIGHTHOUSE_X, 7.9f, LIGHTHOUSE_Z, 0.8f, 0.0f, 8.8f);

    DrawOfficeShell();
    DrawOfficeFurniture();
}

void Marina::DrawOfficeShell() const
{
    const float x1 = OFFICE_X1, x2 = OFFICE_X2, z1 = OFFICE_Z1, z2 = OFFICE_Z2;
    const float h = OFFICE_H, t = 0.2f;
    const float d1 = OFFICE_DOOR_X - OFFICE_DOOR_HALF;
    const float d2 = OFFICE_DOOR_X + OFFICE_DOOR_HALF;

    glColor3f(1, 1, 1);
    Texture(woodTexture);
    Floor(x1, x2, z1, z2, 0.1f, 2.0f);

    glColor3f(0.75f, 0.88f, 0.95f);
    Shapes::Box(x1, x1 + t, 0, h, z1, z2);                       // left
    Shapes::Box(x1, x2, 0, h, z1, z1 + t);                       // back

    // Right wall with a window towards the water.
    Shapes::Box(x2 - t, x2, 0, 1.0f, z1, z2);
    Shapes::Box(x2 - t, x2, 2.5f, h, z1, z2);
    Shapes::Box(x2 - t, x2, 1.0f, 2.5f, z1, -12.0f);
    Shapes::Box(x2 - t, x2, 1.0f, 2.5f, -8.0f, z2);

    // Front wall: door in the middle, a window on each side.
    Shapes::Box(d1, d2, OFFICE_DOOR_H, h, z2 - t, z2);
    for (int side = 0; side < 2; side++)
    {
        const float a = side ? d2 : x1, b = side ? x2 : d1;
        Shapes::Box(a, b, 0, 1.0f, z2 - t, z2);
        Shapes::Box(a, b, 2.5f, h, z2 - t, z2);
        Shapes::Box(a, a + 0.6f, 1.0f, 2.5f, z2 - t, z2);
        Shapes::Box(b - 0.6f, b, 1.0f, 2.5f, z2 - t, z2);
    }

    // Roof.
    glColor3f(0.8f, 0.45f, 0.3f);
    Shapes::Box(x1 - 0.4f, x2 + 0.4f, h, h + 0.25f, z1 - 0.4f, z2 + 0.4f);
    Shapes::Box(x1 + 0.6f, x2 - 0.6f, h + 0.25f, h + 0.6f,
                z1 + 0.6f, z2 - 0.6f);
}

void Marina::DrawOfficeFurniture() const
{
    glColor3f(1, 1, 1);
    Texture(woodTexture);
    Shapes::Box(4.2f, 6.6f, 0.95f, 1.08f, -12.4f, -11.4f, 1.0f);   // desk
    for (int i = 0; i < 4; i++)
    {
        const float x = (i % 2) ? 6.4f : 4.3f, z = (i / 2) ? -11.6f : -12.3f;
        Shapes::Box(x, x + 0.12f, 0.1f, 0.95f, z, z + 0.12f);
    }
    Shapes::Box(4.9f, 5.7f, 0.55f, 0.65f, -13.4f, -12.7f);         // chair
    Shapes::Box(4.9f, 5.7f, 0.65f, 1.6f, -13.5f, -13.35f);
    Shapes::Box(5.25f, 5.35f, 0.1f, 0.55f, -13.1f, -13.0f);

    for (int level = 0; level < 3; level++)                        // shelves
    {
        const float y = 0.6f + level * 0.8f;
        Shapes::Box(8.2f, 10.7f, y, y + 0.08f, -13.8f, -13.2f, 1.0f);
    }
    Shapes::Box(8.2f, 8.3f, 0.1f, 2.6f, -13.8f, -13.2f);
    Shapes::Box(10.6f, 10.7f, 0.1f, 2.6f, -13.8f, -13.2f);

    glDisable(GL_TEXTURE_2D);
    for (int i = 0; i < 18; i++)                                   // books
    {
        glColor3f(0.3f + 0.6f * ((i * 3) % 5) / 4, 0.25f + 0.1f * (i % 4),
                  0.35f + 0.5f * (i % 3) / 2);
        const float x = 8.4f + (i % 6) * 0.34f, y = 0.68f + (i / 6) * 0.8f;
        Shapes::Box(x, x + 0.24f, y, y + 0.4f + 0.08f * (i % 3),
                    -13.7f, -13.35f);
    }

    // Sea map on the left wall: paper, islands and a route.
    glColor3f(0.93f, 0.87f, 0.66f);
    Shapes::Box(3.2f, 3.25f, 1.3f, 2.7f, -11.5f, -8.5f);
    glColor3f(0.35f, 0.6f, 0.3f);
    Shapes::Ellipsoid(3.26f, 2.2f, -10.6f, 0.02f, 0.25f, 0.45f);
    Shapes::Ellipsoid(3.26f, 1.7f, -9.3f, 0.02f, 0.2f, 0.35f);
    glColor3f(0.8f, 0.15f, 0.1f);
    for (int i = 0; i < 8; i++)
        Shapes::Ellipsoid(3.27f, 2.1f - i * 0.055f, -10.1f + i * 0.09f,
                          0.02f, 0.025f, 0.025f, 8, 6);

    // Ship wheel and life rings on the back wall.
    glColor3f(0.55f, 0.35f, 0.15f);
    Shapes::Torus(6.8f, 2.2f, -13.7f, 0.55f, 0.07f);
    for (int i = 0; i < 4; i++)
    {
        glPushMatrix();
        glTranslatef(6.8f, 2.2f, -13.7f);
        glRotatef(i * 45.0f, 0, 0, 1);
        Shapes::Box(-0.7f, 0.7f, -0.03f, 0.03f, -0.03f, 0.03f);
        glPopMatrix();
    }
    glColor3f(0.95f, 0.35f, 0.1f);
    Shapes::Torus(4.2f, 2.3f, -13.72f, 0.38f, 0.1f);

    // Globe on the desk.
    glColor3f(0.2f, 0.5f, 0.85f);
    Shapes::Ellipsoid(4.6f, 1.38f, -11.9f, 0.22f, 0.22f, 0.22f);
    glColor3f(0.7f, 0.55f, 0.2f);
    Shapes::Cylinder(4.6f, 1.08f, -11.9f, 0.14f, 0.04f, 1.18f, 10);
}

void Marina::DrawVehicles() const
{
    glDisable(GL_TEXTURE_2D);
    motorBoat.Draw();
    pufferBoat.Draw();
    sailBoat.Draw();
    submarine.Draw(hatch.Angle());
}

void Marina::DrawMoving() const
{
    DrawVehicles();

    // Office door turns around its left edge.
    glColor3f(1, 1, 1);
    Texture(doorTexture);
    glPushMatrix();
    glTranslatef(OFFICE_DOOR_X - OFFICE_DOOR_HALF, 0, OFFICE_Z2 - 0.1f);
    glRotatef(officeDoor.Angle(), 0, 1, 0);
    const float w = 2 * OFFICE_DOOR_HALF, dh = OFFICE_DOOR_H;
    for (int side = -1; side <= 1; side += 2)
    {
        const float z = side * 0.06f;
        const float a[3] = { 0, 0.1f, z }, b[3] = { w, 0.1f, z },
                    c[3] = { w, dh, z }, d[3] = { 0, dh, z };
        Shapes::Quad(a, b, c, d);
    }
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);

    // Crane: the arm swings and the hook goes up and down.
    glPushMatrix();
    glTranslatef(9.0f, 5.0f, 12.0f);
    glRotatef(-10.0f + 45.0f * sinf(time * 0.3f), 0, 1, 0);
    glColor3f(0.95f, 0.75f, 0.1f);
    Shapes::Box(-1.8f, 7.0f, 0, 0.35f, -0.2f, 0.2f);
    glColor3f(0.35f, 0.35f, 0.38f);
    Shapes::Box(-1.8f, -0.9f, -0.5f, 0, -0.4f, 0.4f);
    const float hook = -2.2f + 1.2f * sinf(time * 0.8f);
    Shapes::Box(6.48f, 6.52f, hook, 0, -0.02f, 0.02f);
    glColor3f(0.65f, 0.45f, 0.25f);
    Shapes::Box(6.1f, 6.9f, hook - 0.8f, hook, -0.4f, 0.4f);
    glPopMatrix();

    // Flag waving on the office roof.
    glColor3f(0.75f, 0.75f, 0.78f);
    Shapes::Cylinder(4.0f, 3.6f, -7.0f, 0.06f, 0.06f, 6.2f, 8);
    glColor3f(0.1f, 0.45f, 0.85f);
    for (int i = 0; i < 12; i++)
    {
        const float a = i * 0.14f, b = a + 0.14f;
        const float za = -7.0f + 0.2f * a * sinf(a * 4 - time * 5);
        const float zb = -7.0f + 0.2f * b * sinf(b * 4 - time * 5);
        const float p0[3] = { 4.0f + a, 5.2f, za }, p1[3] = { 4.0f + b, 5.2f, zb },
                    p2[3] = { 4.0f + b, 6.1f, zb }, p3[3] = { 4.0f + a, 6.1f, za };
        Shapes::Quad(p0, p1, p2, p3);
    }

    // Curtains of the front windows.
    glColor3f(0.7f, 0.15f, 0.2f);
    const float wx[2][2] = {
        { OFFICE_X1 + 0.6f, OFFICE_DOOR_X - OFFICE_DOOR_HALF - 0.6f },
        { OFFICE_DOOR_X + OFFICE_DOOR_HALF + 0.6f, OFFICE_X2 - 0.6f } };
    for (int i = 0; i < 2; i++)
    {
        const float half = (wx[i][1] - wx[i][0]) * 0.5f;
        const float cover = half * (0.18f + 0.82f * curtain);
        const float z = OFFICE_Z2 - 0.3f;
        Shapes::Box(wx[i][0], wx[i][0] + cover, 0.95f, 2.6f, z - 0.03f, z);
        Shapes::Box(wx[i][1] - cover, wx[i][1], 0.95f, 2.6f, z - 0.03f, z);
    }

    // Desk lamp (glows when on).
    glColor3f(0.3f, 0.3f, 0.32f);
    Shapes::Cylinder(6.2f, 1.08f, -12.0f, 0.04f, 0.04f, 1.6f, 8);
    if (lampOn)
    {
        const GLfloat glow[] = { 0.8f, 0.65f, 0.25f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, glow);
    }
    glColor3f(0.95f, 0.8f, 0.35f);
    Shapes::Cylinder(6.2f, 1.55f, -12.0f, 0.3f, 0.12f, 1.85f);
    const GLfloat none[] = { 0, 0, 0, 1 };
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, none);

    // Floating buoys and the beach ball.
    for (int i = 0; i < BUOYS; i++)
    {
        const float y = WATER_Y + 0.08f * sinf(time * 2 + i);
        glColor3f(0.95f, 0.3f, 0.08f);
        Shapes::Ellipsoid(buoys[i].x, y + 0.1f, buoys[i].z, 0.35f, 0.32f, 0.35f);
        glColor3f(0.95f, 0.95f, 0.9f);
        Shapes::Cylinder(buoys[i].x, y + 0.35f, buoys[i].z, 0.06f, 0.03f,
                         y + 0.9f, 8);
    }
    glPushMatrix();
    glTranslatef(ball.x, 0.5f, ball.z);
    glRotatef(ball.x * 130.0f, 0, 0, -1);
    glRotatef(ball.z * 130.0f, 1, 0, 0);
    glColor3f(0.9f, 0.15f, 0.2f);
    Shapes::Ellipsoid(0, 0, 0, 0.45f, 0.45f, 0.45f);
    glColor3f(1, 1, 1);
    Shapes::Torus(0, 0, 0, 0.44f, 0.06f);
    glPopMatrix();
}

static void WaterQuad()
{
    const int n = 24;
    glNormal3f(0, 1, 0);
    for (int i = 0; i < n; i++)
    {
        const float a = WATER_X1 + (WATER_X2 - WATER_X1) * i / n;
        const float b = WATER_X1 + (WATER_X2 - WATER_X1) * (i + 1) / n;
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= n; j++)
        {
            const float z = WATER_Z1 + (WATER_Z2 - WATER_Z1) * j / n;
            glVertex3f(a, WATER_Y, z);
            glVertex3f(b, WATER_Y, z);
        }
        glEnd();
    }
}

// Mirror image of the boats in the water (stencil buffer).
void Marina::DrawReflection()
{
    GLint bits = 0;
    glGetIntegerv(GL_STENCIL_BITS, &bits);
    if (bits == 0)
        return;

    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glDisable(GL_TEXTURE_2D);

    // 1. Mark the visible water pixels.
    glClearStencil(0);
    glClear(GL_STENCIL_BUFFER_BIT);
    glEnable(GL_STENCIL_TEST);
    glStencilFunc(GL_ALWAYS, 1, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    glDepthMask(GL_FALSE);
    WaterQuad();

    // 2. Clear the depth there, then draw the boats upside down.
    glStencilFunc(GL_EQUAL, 1, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_ALWAYS);
    glDepthRange(1.0, 1.0);
    WaterQuad();
    glDepthRange(0.0, 1.0);
    glDepthFunc(GL_LEQUAL);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

    glPushMatrix();
    glTranslatef(0, 2 * WATER_Y, 0);
    glScalef(1, -1, 1);
    DrawVehicles();
    glPopMatrix();

    // 3. Clear the depth again for the real objects.
    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    glDepthFunc(GL_ALWAYS);
    glDepthRange(1.0, 1.0);
    WaterQuad();
    glDepthRange(0.0, 1.0);

    glPopAttrib();
}

void Marina::DrawTransparent(bool nightMode) const
{
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT |
                 GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    if (nightMode) glColor4f(0.02f, 0.12f, 0.3f, 0.6f);
    else           glColor4f(0.05f, 0.45f, 0.65f, 0.55f);
    WaterQuad();

    // Moving wave lines.
    glDisable(GL_LIGHTING);
    glColor4f(0.8f, 0.95f, 1.0f, nightMode ? 0.12f : 0.3f);
    for (float z = WATER_Z1 + 1; z < WATER_Z2; z += 2.2f)
    {
        glBegin(GL_LINE_STRIP);
        for (float x = WATER_X1; x <= WATER_X2; x += 0.5f)
            glVertex3f(x, WATER_Y + 0.02f, z + 0.25f * sinf(x * 1.5f + time * 2));
        glEnd();
    }

    // Lighthouse lamp and its rotating beam.
    glColor4f(1.0f, 0.95f, 0.5f, 0.75f);
    Shapes::Cylinder(LIGHTHOUSE_X, 7.0f, LIGHTHOUSE_Z, 0.55f, 0.55f, 7.9f);
    if (nightMode)
    {
        glPushMatrix();
        glTranslatef(LIGHTHOUSE_X, 7.45f, LIGHTHOUSE_Z);
        glRotatef(time * 40.0f, 0, 1, 0);
        glBegin(GL_TRIANGLE_FAN);
        glColor4f(1.0f, 0.95f, 0.6f, 0.45f);
        glVertex3f(0, 0, 0);
        glColor4f(1.0f, 0.95f, 0.6f, 0.0f);
        for (int i = 0; i <= 16; i++)
        {
            const float a = 2 * PI * i / 16;
            glVertex3f(18.0f, -3.0f + 1.8f * sinf(a), 1.8f * cosf(a));
        }
        glEnd();
        glPopMatrix();
    }

    // Glass: submarine portholes and office windows.
    glEnable(GL_LIGHTING);
    submarine.DrawGlass();
    glColor4f(0.65f, 0.9f, 1.0f, 0.3f);
    const float z = OFFICE_Z2 - 0.1f;
    Shapes::Box(OFFICE_X1 + 0.6f, OFFICE_DOOR_X - OFFICE_DOOR_HALF - 0.6f,
                1.0f, 2.5f, z - 0.02f, z);
    Shapes::Box(OFFICE_DOOR_X + OFFICE_DOOR_HALF + 0.6f, OFFICE_X2 - 0.6f,
                1.0f, 2.5f, z - 0.02f, z);
    Shapes::Box(OFFICE_X2 - 0.12f, OFFICE_X2 - 0.1f, 1.0f, 2.5f,
                -12.0f, -8.0f);
    glPopAttrib();
}

// Point light (desk lamp) and spot light (lighthouse).
void Marina::SetLights(bool nightMode) const
{
    const GLfloat lampPos[] = { 6.2f, 2.4f, -11.0f, 1.0f };
    const GLfloat warm[] = { 0.9f, 0.7f, 0.4f, 1.0f };
    const GLfloat black[] = { 0, 0, 0, 1 };
    glLightfv(GL_LIGHT3, GL_POSITION, lampPos);
    glLightfv(GL_LIGHT3, GL_DIFFUSE, warm);
    glLightfv(GL_LIGHT3, GL_AMBIENT, black);
    glLightf(GL_LIGHT3, GL_LINEAR_ATTENUATION, 0.12f);
    if (lampOn) glEnable(GL_LIGHT3);

    if (nightMode)
    {
        const float a = time * 40.0f * PI / 180.0f;
        const GLfloat pos[] = { LIGHTHOUSE_X, 7.45f, LIGHTHOUSE_Z, 1.0f };
        const GLfloat dir[] = { cosf(a), -0.35f, -sinf(a) };
        const GLfloat white[] = { 1.0f, 0.95f, 0.7f, 1.0f };
        glLightfv(GL_LIGHT4, GL_POSITION, pos);
        glLightfv(GL_LIGHT4, GL_SPOT_DIRECTION, dir);
        glLightfv(GL_LIGHT4, GL_DIFFUSE, white);
        glLightf(GL_LIGHT4, GL_SPOT_CUTOFF, 20.0f);
        glLightf(GL_LIGHT4, GL_SPOT_EXPONENT, 4.0f);
        glEnable(GL_LIGHT4);
    }
}

void Marina::Draw(bool nightMode)
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT |
                 GL_TEXTURE_BIT);
    glPushMatrix();
    glTranslatef(ORIGIN_X, 0, ORIGIN_Z);

    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);
    glDisable(GL_CULL_FACE);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    SetLights(nightMode);

    DrawReflection();

    // Parts that never move are built once (display list).
    if (!glIsList(staticList))
    {
        staticList = glGenLists(1);
        glNewList(staticList, GL_COMPILE);
        DrawStatic();
        glEndList();
    }
    glCallList(staticList);

    DrawMoving();
    DrawTransparent(nightMode);

    glPopMatrix();
    glPopAttrib();
}

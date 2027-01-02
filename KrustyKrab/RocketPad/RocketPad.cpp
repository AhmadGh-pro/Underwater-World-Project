#include <cmath>
#include "RocketPad.h"
#include "../texture.h"
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
// World position of the pad (zone: x 45..65, z 6..28)
static const float PAD_X = 55.0f;
static const float PAD_Z = 17.0f;
static const float PAD_TOP = 1.0f;

// Flight: x = AMPLITUDE * sin(FREQUENCY * t), y = SPEED * t
static const float AMPLITUDE = 2.0f;
static const float FREQUENCY = 2.5f;
static const float SPEED = 4.0f;
static const float MAX_HEIGHT = 40.0f;

RocketPad::RocketPad()
    : launched(false), flightTime(0.0f), asphaltTexture(0), metalTexture(0), quadric(NULL)
{
}

RocketPad::~RocketPad()
{
    if (quadric)
        gluDeleteQuadric(quadric);
}

bool RocketPad::Initialize()
{
mciSendStringA("open \"sounds\\launch.mp3\" type mpegvideo alias rocket",
               NULL, 0, NULL);
    char path[] = "Textures\\Seabed\\asphalt.bmp";
    asphaltTexture = LoadTexture(path);
    char metal[] = "Textures\\restorant body\\metalwall.bmp";
    metalTexture = LoadTexture(metal);

    quadric = gluNewQuadric();
    if (!quadric)
        return false;
    gluQuadricTexture(quadric, GL_TRUE);   // texture coordinates for cylinders
    return asphaltTexture != -1 && metalTexture != -1;
}

void RocketPad::Launch()
{
    if (!launched)
    {
        launched = true;
        flightTime = 0.0f;
	launched = true;
flightTime = 0.0f;
mciSendStringA("play rocket from 0", NULL, 0, NULL);

    }
}

void RocketPad::Reset()
{
    launched = false;

    flightTime = 0.0f;
	mciSendStringA("stop rocket", NULL, 0, NULL);
}

void RocketPad::Update(float deltaTime)
{
    // Stop counting once the rocket is out of sight
    if (launched && SPEED * flightTime < MAX_HEIGHT)
        flightTime += deltaTime;
}

void RocketPad::Draw()
{
    // Save the state so other zones are not affected
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glEnable(GL_LIGHTING);

    DrawStreet();

    glEnable(GL_TEXTURE_2D);             // metal texture for the whole pad
    glBindTexture(GL_TEXTURE_2D, metalTexture);
    glPushMatrix();
    glTranslatef(PAD_X, 0.0f, PAD_Z);   // local coordinates from here
    DrawPlatform();
    DrawTower();
    DrawRocket();
    glPopMatrix();

    glPopAttrib();
}

// Extends the main street from x = 30 to the pad
void RocketPad::DrawStreet()
{
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, asphaltTexture);
    glColor3f(1.0f, 1.0f, 1.0f);
    glNormal3f(0.0f, 1.0f, 0.0f);

    glBegin(GL_QUADS);
    for (float x = 30.0f; x < PAD_X; x += 1.0f)
    {
        for (float z = 28.0f; z < 38.0f; z += 1.0f)
        {
            // Street is z 30..38; near the pad it also reaches z 28
            if (z < 30.0f && x < PAD_X - 4.0f)
                continue;

            glTexCoord2f(x / 12.0f, z / 12.0f);
            glVertex3f(x, 0.05f, z);
            glTexCoord2f(x / 12.0f, (z + 1) / 12.0f);
            glVertex3f(x, 0.05f, z + 1);
            glTexCoord2f((x + 1) / 12.0f, (z + 1) / 12.0f);
            glVertex3f(x + 1, 0.05f, z + 1);
            glTexCoord2f((x + 1) / 12.0f, z / 12.0f);
            glVertex3f(x + 1, 0.05f, z);
        }
    }
    glEnd();
}

// Box with its bottom center at (x, y, z)
void RocketPad::DrawBox(float x, float y, float z, float w, float h, float d)
{
    float x1 = x - w / 2, x2 = x + w / 2;
    float y1 = y, y2 = y + h;
    float z1 = z - d / 2, z2 = z + d / 2;

    // One texture repeat every 3 units
    float u = w / 3.0f, v = h / 3.0f, q = d / 3.0f;

    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);
    glTexCoord2f(0, 0); glVertex3f(x1, y1, z2);
    glTexCoord2f(u, 0); glVertex3f(x2, y1, z2);
    glTexCoord2f(u, v); glVertex3f(x2, y2, z2);
    glTexCoord2f(0, v); glVertex3f(x1, y2, z2);
    glNormal3f(0, 0, -1);
    glTexCoord2f(0, 0); glVertex3f(x2, y1, z1);
    glTexCoord2f(u, 0); glVertex3f(x1, y1, z1);
    glTexCoord2f(u, v); glVertex3f(x1, y2, z1);
    glTexCoord2f(0, v); glVertex3f(x2, y2, z1);
    glNormal3f(1, 0, 0);
    glTexCoord2f(0, 0); glVertex3f(x2, y1, z2);
    glTexCoord2f(q, 0); glVertex3f(x2, y1, z1);
    glTexCoord2f(q, v); glVertex3f(x2, y2, z1);
    glTexCoord2f(0, v); glVertex3f(x2, y2, z2);
    glNormal3f(-1, 0, 0);
    glTexCoord2f(0, 0); glVertex3f(x1, y1, z1);
    glTexCoord2f(q, 0); glVertex3f(x1, y1, z2);
    glTexCoord2f(q, v); glVertex3f(x1, y2, z2);
    glTexCoord2f(0, v); glVertex3f(x1, y2, z1);
    glNormal3f(0, 1, 0);
    glTexCoord2f(0, 0); glVertex3f(x1, y2, z2);
    glTexCoord2f(u, 0); glVertex3f(x2, y2, z2);
    glTexCoord2f(u, q); glVertex3f(x2, y2, z1);
    glTexCoord2f(0, q); glVertex3f(x1, y2, z1);
    glEnd();
}

// True if the camera would walk into the platform or the tower
bool RocketPad::Blocks(float x, float y, float z) const
{
    const float half = 6.4f;   // platform half size + small margin
    return y < 10.0f &&
           fabsf(x - PAD_X) < half && fabsf(z - PAD_Z) < half;
}

void RocketPad::DrawPlatform()
{
    glColor3f(0.55f, 0.55f, 0.58f);
    DrawBox(0.0f, 0.0f, 0.0f, 12.0f, PAD_TOP, 12.0f);

    glColor3f(0.9f, 0.75f, 0.1f);       // yellow launch spot
    DrawBox(0.0f, PAD_TOP, 0.0f, 3.0f, 0.05f, 3.0f);
}

void RocketPad::DrawTower()
{
    glColor3f(0.7f, 0.15f, 0.1f);

    // Two columns with horizontal bars
    DrawBox(-4.0f, PAD_TOP, -0.8f, 0.3f, 8.0f, 0.3f);
    DrawBox(-4.0f, PAD_TOP, 0.8f, 0.3f, 8.0f, 0.3f);
    for (int i = 1; i <= 5; i++)
        DrawBox(-4.0f, PAD_TOP + i * 1.5f, 0.0f, 0.2f, 0.2f, 1.9f);
}

void RocketPad::DrawRocket()
{
    if (launched)   // draw the sine path behind the rocket
    {
        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
        glDisable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);
        glLineWidth(3.0f);
        glColor3f(1.0f, 0.9f, 0.2f);
        glBegin(GL_LINE_STRIP);
        for (float s = 0.0f; s <= flightTime; s += 0.05f)
            glVertex3f(AMPLITUDE * sinf(FREQUENCY * s),
                       PAD_TOP + 0.8f + SPEED * s, 0.0f);
        glEnd();
        glPopAttrib();
    }

    float t = flightTime;
    if (launched && SPEED * t >= MAX_HEIGHT)
        return;

    float x = AMPLITUDE * sinf(FREQUENCY * t);
    float y = SPEED * t;

    // Lean the rocket along the path direction
    float dx = launched ? AMPLITUDE * FREQUENCY * cosf(FREQUENCY * t) : 0.0f;
    float tilt = -atan2f(dx, SPEED) * 180.0f / 3.14159265f * 0.4f;
    if (t < 1.0f)
        tilt *= t;   // start upright, then lean smoothly

    glPushMatrix();
    glTranslatef(x, PAD_TOP + 0.8f + y, 0.0f);
    glRotatef(tilt, 0.0f, 0.0f, 1.0f);

    // Body (GLU cylinders grow along Z, so rotate it to point up)
    glColor3f(0.92f, 0.92f, 0.95f);
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, 0.8, 0.8, 4.0, 32, 8);

    glColor3f(0.85f, 0.1f, 0.1f);       // nose cone
    glTranslatef(0.0f, 0.0f, 4.0f);
    gluCylinder(quadric, 0.8, 0.0, 1.8, 32, 8);
    glPopMatrix();

    glColor3f(0.2f, 0.6f, 0.9f);        // round window
    glPushMatrix();
    glTranslatef(0.0f, 2.8f, 0.8f);
    gluDisk(quadric, 0.0, 0.35, 24, 1);
    glPopMatrix();

    glColor3f(0.85f, 0.1f, 0.1f);       // four fins
    for (int i = 0; i < 4; i++)
    {
        glPushMatrix();
        glRotatef(i * 90.0f, 0.0f, 1.0f, 0.0f);
        glBegin(GL_TRIANGLES);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(0.8f, 1.5f, 0.0f);
        glVertex3f(0.8f, 0.0f, 0.0f);
        glVertex3f(1.8f, -0.8f, 0.0f);
        glEnd();
        glPopMatrix();
    }

    if (launched)                       // flickering flame under the rocket
    {
        float length = 1.5f + 0.4f * sinf(t * 40.0f);
        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
        glDisable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);   // point down
        glColor3f(1.0f, 0.45f, 0.0f);
        gluCylinder(quadric, 0.6, 0.0, length, 24, 1);
        glColor3f(1.0f, 0.9f, 0.2f);
        gluCylinder(quadric, 0.35, 0.0, length * 1.2f, 24, 1);
        glPopAttrib();
    }

    glPopMatrix();
}

#include <windows.h>
#include <gl.h>
#include <glu.h>
#include <cmath>
#include <cstdio>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

#if __has_include("Model_3DS.h")
#include "Model_3DS.h"
#else
#include "../Model_3DS.h"
#endif

#include "JellyfishField.h"

namespace
{
    const float PI = 3.14159265f;

    const float CENTER_X = -64.0f;
    const float CENTER_Z = 34.0f;
    const float GATE_HALF = 5.0f;
    const float SIGN_X = -28.0f;
    const float SIGN_OFFSET_Z = 6.0f;
    const unsigned long INTRO_PERIOD_MS = 9000;
    const float RADIUS_X = 32.0f;
    const float RADIUS_Z = 55.0f;

    const float GYM_X = -64.0f;
    const float GYM_Z = 0.0f;

    bool NearGym(float x, float z)
    {
        return fabsf(x - GYM_X) < 11.0f && fabsf(z - GYM_Z) < 9.0f;
    }

    const int TABLE_SIZE = 1021;

    float Noise(int i, float k)
    {
        static float table[TABLE_SIZE];
        static bool filled = false;
        if (!filled)
        {
            unsigned int seed = 2027;
            for (int n = 0; n < TABLE_SIZE; n++)
            {
                seed = seed * 1103515245u + 12345u;
                table[n] = ((seed >> 16) & 0x7FFF) / 32768.0f;
            }
            filled = true;
        }
        unsigned int index = (unsigned int)i * 31u + (unsigned int)(k * 100.0f);
        return table[index % TABLE_SIZE];
    }

    float Height(float x, float z)
    {
        float dx = x < -75.0f ? -75.0f - x : (x > 75.0f ? x - 75.0f : 0.0f);
        float dz = z < -65.0f ? -65.0f - z : (z > 80.0f ? z - 80.0f : 0.0f);
        float t = sqrtf(dx * dx + dz * dz) / 22.0f;
        if (t > 1.0f) t = 1.0f;
        return 1.2f * sinf(x * 0.25f) * cosf(z * 0.22f) * t * t * (3.0f - 2.0f * t);
    }

    void RockPoint(int seed, int i, int j, float p[3])
    {
        int k = i % 10;
        float a = k * 2.0f * PI / 10.0f;
        float b = j * PI / 6.0f;
        float r = (j == 0 || j == 6) ? 1.0f : 0.7f + Noise(seed * 97 + j * 13 + k, 12.9898f) * 0.6f;
        p[0] = sinf(b) * cosf(a) * r;
        p[1] = cosf(b) * r;
        p[2] = sinf(b) * sinf(a) * r;
    }

    void Triangle(const float a[3], const float b[3], const float c[3])
    {
        float u[3] = { b[0] - a[0], b[1] - a[1], b[2] - a[2] };
        float v[3] = { c[0] - a[0], c[1] - a[1], c[2] - a[2] };
        glNormal3f(u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]);
        glVertex3fv(a);
        glVertex3fv(b);
        glVertex3fv(c);
    }

    void Rock(int seed, float x, float z, float size)
    {
        glPushMatrix();
        glTranslatef(x, Height(x, z) + size * 0.35f, z);
        glScalef(size, size * 0.75f, size);

        glBegin(GL_TRIANGLES);
        for (int j = 0; j < 6; j++)
            for (int i = 0; i < 10; i++)
            {
                float a[3], b[3], c[3], d[3];
                RockPoint(seed, i, j, a);
                RockPoint(seed, i + 1, j, b);
                RockPoint(seed, i + 1, j + 1, c);
                RockPoint(seed, i, j + 1, d);
                if (j > 0) Triangle(a, b, c);
                if (j < 5) Triangle(a, c, d);
            }
        glEnd();
        glPopMatrix();
    }

    void Tube(float bottom, float top, float height)
    {
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= 8; i++)
        {
            float a = i * 2.0f * PI / 8.0f;
            float c = cosf(a), s = sinf(a);
            glNormal3f(c, 0.0f, s);
            glVertex3f(c * top, height, s * top);
            glVertex3f(c * bottom, 0.0f, s * bottom);
        }
        glEnd();
    }

    void Branch(float length, float radius, int depth)
    {
        Tube(radius, radius * 0.6f, length);
        if (depth == 0) return;

        glPushMatrix();
        glTranslatef(0.0f, length * 0.9f, 0.0f);
        for (int i = 0; i < 3; i++)
        {
            glPushMatrix();
            glRotatef(i * 120.0f + depth * 40.0f, 0.0f, 1.0f, 0.0f);
            glRotatef(38.0f, 0.0f, 0.0f, 1.0f);
            Branch(length * 0.72f, radius * 0.6f, depth - 1);
            glPopMatrix();
        }
        glPopMatrix();
    }

    void Box(float sx, float sy, float sz)
    {
        float x = sx / 2, y = sy / 2, z = sz / 2;
        glBegin(GL_QUADS);
        glNormal3f(0, 1, 0);  glVertex3f(-x, y, -z); glVertex3f(-x, y, z);  glVertex3f(x, y, z);    glVertex3f(x, y, -z);
        glNormal3f(0, -1, 0); glVertex3f(-x, -y, -z); glVertex3f(x, -y, -z); glVertex3f(x, -y, z);  glVertex3f(-x, -y, z);
        glNormal3f(0, 0, 1);  glVertex3f(-x, -y, z); glVertex3f(x, -y, z);  glVertex3f(x, y, z);    glVertex3f(-x, y, z);
        glNormal3f(0, 0, -1); glVertex3f(-x, -y, -z); glVertex3f(-x, y, -z); glVertex3f(x, y, -z);  glVertex3f(x, -y, -z);
        glNormal3f(1, 0, 0);  glVertex3f(x, -y, -z); glVertex3f(x, y, -z);  glVertex3f(x, y, z);    glVertex3f(x, -y, z);
        glNormal3f(-1, 0, 0); glVertex3f(-x, -y, -z); glVertex3f(-x, -y, z); glVertex3f(-x, y, z);  glVertex3f(-x, y, -z);
        glEnd();
    }
    // ====================
    //Spongpop
    //===================
    void TexturedBox(float sx, float sy, float sz,
        float u0 = 0.0f, float v0 = 0.0f, float u1 = 1.0f, float v1 = 1.0f)
    {
        float x = sx * 0.5f, y = sy * 0.5f, z = sz * 0.5f;
        glBegin(GL_QUADS);
        // 1.أمام 
        glNormal3f(0, 0, 1);
        glVertex3f(-x, -y, z);
        glVertex3f(x, -y, z);
        glVertex3f(x, y, z);
        glVertex3f(-x, y, z);
        //2. خلف 
        glNormal3f(0, 0, -1);
        glTexCoord2f(u1, v0); glVertex3f(-x, -y, -z);
        glTexCoord2f(u1, v1); glVertex3f(-x, y, -z);
        glTexCoord2f(u0, v1); glVertex3f(x, y, -z);
        glTexCoord2f(u0, v0); glVertex3f(x, -y, -z);
        //3. يمين 
        glNormal3f(1, 0, 0);
        glTexCoord2f(u0, v0); glVertex3f(x, -y, z);
        glTexCoord2f(u1, v0); glVertex3f(x, -y, -z);
        glTexCoord2f(u1, v1); glVertex3f(x, y, -z);
        glTexCoord2f(u0, v1); glVertex3f(x, y, z);
        // 4.يسار 
        glNormal3f(-1, 0, 0);
        glVertex3f(-x, -y, -z);
        glVertex3f(-x, y, -z);
        glVertex3f(-x, y, z);
        glVertex3f(-x, -y, z);
        //5. أعلى 
        glNormal3f(0, 1, 0);
        glVertex3f(-x, y, z);
        glVertex3f(x, y, z);
        glVertex3f(x, y, -z);
        glVertex3f(-x, y, -z);
        //6. أسفل
        glNormal3f(0, -1, 0);
        glVertex3f(-x, -y, -z);
        glVertex3f(x, -y, -z);
        glVertex3f(x, -y, z);
        glVertex3f(-x, -y, z);
        glEnd();
    }

    //=========================
    //mucsuls
    //=========================
    void TexturedBall(float x, float y, float z, float sx, float sy, float sz)
    {
        static GLUquadric* q = NULL;
        if (!q)
        {
            q = gluNewQuadric();
            gluQuadricNormals(q, GLU_SMOOTH);
        }
        glPushMatrix();
        glTranslatef(x, y, z);
        glScalef(sx, sy, sz);
        gluSphere(q, 1.0, 16, 12);
        glPopMatrix();
    }

    // قرص وزن: اسطوانة مسكرة من الطرفين، محورها X
    void Plate(float x, float radius, float width)
    {
        glPushMatrix();
        glTranslatef(x - width / 2, 0.0f, 0.0f);
        glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);
        Tube(radius, radius, width);

        for (int side = 0; side < 2; side++)
        {
            float y = side * width;
            glNormal3f(0.0f, side ? 1.0f : -1.0f, 0.0f);
            glBegin(GL_TRIANGLE_FAN);
            glVertex3f(0.0f, y, 0.0f);
            for (int i = 0; i <= 8; i++)
            {
                float a = i * 2.0f * PI / 8.0f;
                glVertex3f(cosf(a) * radius, y, sinf(a) * radius);
            }
            glEnd();
        }
        glPopMatrix();
    }

     // ==========
    // bar
   //===========
    void Barbell(float length, float plate)
    {
        glColor3f(0.75f, 0.75f, 0.80f);
        Plate(0.0f, 0.08f, length);

        for (int side = -1; side <= 1; side += 2)
        {
            glColor3f(0.20f, 0.20f, 0.25f);
            Plate(side * length * 0.38f, plate, 0.22f);
            glColor3f(0.75f, 0.15f, 0.15f);
            Plate(side * length * 0.46f, plate * 0.7f, 0.18f);
        }
    }

    //=============
    //Model and tuxtrs
    //============
    char MODEL_FILE[] = "JellyfishField\\model\\Gym\\Larry.3ds";
    char TEXTURE_FILE[] = "JellyfishField\\model\\Gym\\body.bmp";
    const float MODEL_HEIGHT = 3.5f;
    const float MODEL_TILT = 90.0f;

   

    bool FileExists(const char* name)
    {
        FILE* f = NULL;
        if (fopen_s(&f, name, "rb") != 0 || !f) return false;
        fclose(f);
        return true;
    }

    void PlayWav(const char* file, const char* alias)
    {
        char command[200];
        sprintf_s(command, "open \"%s\" type mpegvideo alias %s", file, alias);
        mciSendStringA(command, NULL, 0, NULL);
        sprintf_s(command, "play %s from 0", alias);
        mciSendStringA(command, NULL, 0, NULL);
    }

    void Ball(float x, float y, float z, float sx, float sy, float sz)
    {
        static GLUquadric* q = gluNewQuadric();
        glPushMatrix();
        glTranslatef(x, y, z);
        glScalef(sx, sy, sz);
        gluSphere(q, 1.0, 16, 12);
        glPopMatrix();
    }

    void DomePoint(float r, float a, float b)
    {
        float x = sinf(b) * cosf(a);
        float y = cosf(b);
        float z = sinf(b) * sinf(a);
        glNormal3f(x, y, z);
        glVertex3f(x * r, y * r * 0.75f, z * r);
    }

    void DomePatch(float r, float a1, float a2, float b1, float b2, int slices, int stacks)
    {
        for (int s = 0; s < stacks; s++)
        {
            float top = b1 + (b2 - b1) * s / stacks;
            float bottom = b1 + (b2 - b1) * (s + 1) / stacks;

            glBegin(GL_QUAD_STRIP);
            for (int i = 0; i <= slices; i++)
            {
                float a = a1 + (a2 - a1) * i / slices;
                DomePoint(r, a, top);
                DomePoint(r, a, bottom);
            }
            glEnd();
        }
    }
}

JellyfishField::JellyfishField() : time(0.0f), staticList(0), liftTime(0.0f), lifting(true), keyWasDown(false),
wasAtTop(false), listenerNear(false), modelTried(false), greeted(false),
model(NULL), modelScale(1.0f), modelMinY(0.0f),
introActive(false), introStart(0)
{
    for (int i = 0; i < COUNT; i++)
    {
        float angle = Noise(i, 12.9898f) * 2.0f * PI;
        float dist = sqrtf(Noise(i, 78.233f)) * 0.92f;

        jellies[i].x = CENTER_X + cosf(angle) * dist * RADIUS_X;
        jellies[i].z = CENTER_Z + sinf(angle) * dist * RADIUS_Z;
        if (NearGym(jellies[i].x, jellies[i].z))
            jellies[i].z = -jellies[i].z;
        jellies[i].y = Height(jellies[i].x, jellies[i].z) + 2.0f + Noise(i, 39.425f) * 5.0f;
        jellies[i].size = 0.3f + Noise(i, 93.989f) * 0.8f;
        jellies[i].speed = 0.6f + Noise(i, 15.3f) * 0.9f;
        jellies[i].phase = Noise(i, 27.17f) * 2.0f * PI;
        jellies[i].blue = (i % 7 == 0);
    }

    for (int i = 0; i < GRASS; i++)
    {
        float angle = Noise(i, 11.13f) * 2.0f * PI;
        float dist = sqrtf(Noise(i, 57.71f));

        grass[i][0] = CENTER_X + cosf(angle) * dist * RADIUS_X;
        grass[i][1] = CENTER_Z + sinf(angle) * dist * RADIUS_Z;
        grass[i][2] = 0.35f + Noise(i, 31.37f) * 0.7f;
    }
}

void JellyfishField::Update(float deltaTime)
{
    time += deltaTime;
    UpdateAthlete(deltaTime);
}

void JellyfishField::DrawGround() const
{
    glColor3f(0.42f, 0.70f, 0.28f);

    const int segments = 64;
    const int rings = 20;

    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int r = 0; r < rings; r++)
    {
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= segments; i++)
        {
            float a = 2.0f * PI * i / segments;
            for (int k = 0; k < 2; k++)
            {
                float d = (float)(r + k) / rings;
                float x = CENTER_X + cosf(a) * d * RADIUS_X;
                float z = CENTER_Z - sinf(a) * d * RADIUS_Z;
                float shade = 0.85f + 0.15f * sinf(x * 0.3f) * cosf(z * 0.23f);
                glColor3f(0.42f * shade, 0.70f * shade, 0.28f * shade);
                glVertex3f(x, Height(x, z) + 0.03f, z);
            }
        }
        glEnd();
    }
}

void JellyfishField::DrawRocks() const
{
    for (int i = 0; i < 64; i++)
    {
        float a = i * 2.0f * PI / 64.0f;
        if (cosf(a) > 0.0f && fabsf(sinf(a) * (RADIUS_Z - 1.0f)) < GATE_HALF + 2.5f) continue;

        float jitter = (Noise(i, 3.7f) - 0.5f) * 1.6f;
        float x = CENTER_X + cosf(a) * (RADIUS_X - 1.0f + jitter);
        float z = CENTER_Z + sinf(a) * (RADIUS_Z - 1.0f + jitter);
        glColor3f(0.48f, 0.42f, 0.52f);
        Rock(i, x, z, 1.3f + Noise(i, 45.17f) * 2.2f);
    }

    for (int i = 0; i < 24; i++)
    {
        float a = Noise(i, 66.6f) * 2.0f * PI;
        float d = 0.2f + Noise(i, 19.19f) * 0.6f;
        float x = CENTER_X + cosf(a) * d * RADIUS_X;
        float z = CENTER_Z + sinf(a) * d * RADIUS_Z;
        if (NearGym(x, z)) continue;
        glColor3f(0.55f, 0.47f, 0.45f);
        Rock(100 + i, x, z, 0.6f + Noise(i, 73.3f));
    }
}
  //=======
 // corals
//==========
void JellyfishField::DrawCorals() const
{
    static const float colors[4][3] = {
        { 0.95f, 0.30f, 0.35f }, { 1.00f, 0.60f, 0.15f },
        { 0.65f, 0.30f, 0.80f }, { 0.95f, 0.85f, 0.25f }
    };

    for (int i = 0; i < 60; i++)
    {
        float a = i * 2.0f * PI / 60.0f + Noise(i, 8.8f) * 0.3f;
        if (cosf(a) > 0.9f) continue;

        float inward = 4.0f + Noise(i, 51.5f) * 7.0f;
        float x = CENTER_X + cosf(a) * (RADIUS_X - inward);
        float z = CENTER_Z + sinf(a) * (RADIUS_Z - inward);
        if (NearGym(x, z)) continue;

        glColor3fv(colors[i % 4]);
        glPushMatrix();
        glTranslatef(x, Height(x, z), z);

        if (i % 3 != 0)
        {
            Branch(1.0f + Noise(i, 24.2f), 0.25f, 3);
        }
        else
        {
            for (int t = 0; t < 7; t++)
            {
                glPushMatrix();
                glTranslatef((Noise(i * 7 + t, 3.3f) - 0.5f) * 1.6f, 0.0f,
                    (Noise(i * 7 + t, 5.5f) - 0.5f) * 1.6f);
                Tube(0.18f, 0.28f, 0.8f + Noise(i * 7 + t, 9.9f) * 1.6f);
                glPopMatrix();
            }
        }
        glPopMatrix();
    }
}
  //======= 
 //gym
//========
void JellyfishField::DrawGym() const
{
    glPushMatrix();
    glTranslatef(GYM_X, 0.0f, GYM_Z);

    glColor3f(0.60f, 0.40f, 0.22f);
    glPushMatrix();
    glTranslatef(0.0f, 0.15f, 0.0f);
    Box(18.0f, 0.3f, 14.0f);
    glPopMatrix();

    for (int i = 0; i < 3; i++)
    {
        float plate = 0.5f + i * 0.25f;

        glPushMatrix();
        glTranslatef(-5.5f + i * 5.5f, 0.3f, -2.0f);

        glColor3f(0.35f, 0.35f, 0.40f);
        for (int side = -1; side <= 1; side += 2)
        {
            glPushMatrix();
            glTranslatef(side * 0.9f, 0.6f, 0.0f);
            Box(0.25f, 1.2f, 0.6f);
            glPopMatrix();
        }

        glTranslatef(0.0f, 1.28f, 0.0f);
        Barbell(4.0f, plate);
        glPopMatrix();
    }

    for (int i = 0; i < 6; i++)
    {
        glPushMatrix();
        glTranslatef(-6.0f + i * 2.4f, 0.62f, 4.5f);
        Barbell(1.5f, 0.32f);
        glPopMatrix();
    }

    glColor3f(0.90f, 0.70f, 0.15f);
    for (int side = -1; side <= 1; side += 2)
    {
        glPushMatrix();
        glTranslatef(side * 8.5f, 2.8f, 6.5f);
        Box(0.5f, 5.0f, 0.5f);
        glPopMatrix();
    }
    glPushMatrix();
    glTranslatef(0.0f, 5.5f, 6.5f);
    Box(17.5f, 0.8f, 0.5f);
    glPopMatrix();

    glPopMatrix();
}

  //============================
 // trenning movment and sound
//=============================
void JellyfishField::UpdateAthlete(float deltaTime)
{
    liftTime += deltaTime;

    bool atTop = sinf(liftTime * 2.5f) > 0.9f;
    if (atTop && !wasAtTop && listenerNear) PlayWav("JellyfishField\\sounds\\lift.wav", "gymLift");
    wasAtTop = atTop;
}

  //=======================
 // fsce and body spongpop
//=======================
void Disk(float x, float y, float z, float rx, float ry, float rotY = 0.0f)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(rotY, 0.0f, 1.0f, 0.0f);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0.0f, 0.0f, 0.0f);
    for (int i = 0; i <= 16; i++)
    {
        float a = i * 2.0f * PI / 16.0f;
        glVertex3f(cosf(a) * rx, sinf(a) * ry, 0.0f);
    }
    glEnd();
    glPopMatrix();
}


// سبونج بوب الرياضي مع كل الملامح مرسومة مباشرة بـ OpenGL
void JellyfishField::DrawAthlete() const
{
    float up = (sinf(liftTime * 2.5f) + 1.0f) * 0.5f;   // 0 تحت، 1 فوق
    float barY = 2.65f + up * 1.75f;

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
    glPushMatrix();
    glTranslatef(GYM_X, 0.3f, GYM_Z + 1.8f);
    glDisable(GL_TEXTURE_2D);

    // 1) leg
    glColor3f(0.96f, 0.90f, 0.22f);
    TexturedBall(-0.38f, 0.42f, 0.0f, 0.08f, 0.42f, 0.08f);
    TexturedBall(0.38f, 0.42f, 0.0f, 0.08f, 0.42f, 0.08f);

    // Socks
    glColor3f(0.95f, 0.95f, 0.95f);
    TexturedBall(-0.38f, 0.26f, 0.0f, 0.09f, 0.10f, 0.09f);
    TexturedBall(0.38f, 0.26f, 0.0f, 0.09f, 0.10f, 0.09f);

    // shoes
    glColor3f(0.08f, 0.08f, 0.10f);
    glPushMatrix();
    glTranslatef(-0.38f, 0.10f, 0.08f);
    TexturedBox(0.24f, 0.20f, 0.36f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.38f, 0.10f, 0.08f);
    TexturedBox(0.24f, 0.20f, 0.36f);
    glPopMatrix();

    // 2) short
    glColor3f(0.45f, 0.25f, 0.10f);
    glPushMatrix();
    glTranslatef(0.0f, 0.98f, 0.0f);
    TexturedBox(1.10f, 0.45f, 0.62f);
    glPopMatrix();

    // shirt
    glColor3f(0.96f, 0.96f, 0.96f);
    glPushMatrix();
    glTranslatef(0.0f, 1.18f, 0.32f);
    TexturedBox(0.55f, 0.14f, 0.04f);
    glPopMatrix();

    // red 3kda
    glColor3f(0.85f, 0.10f, 0.10f);
    glPushMatrix();
    glTranslatef(0.0f, 1.04f, 0.34f);
    TexturedBox(0.14f, 0.36f, 0.05f);
    glPopMatrix();

    // mucsuls and hbob
    glColor3f(0.98f, 0.92f, 0.20f);
    glPushMatrix();
    glTranslatef(0.0f, 1.85f, 0.0f);
    TexturedBox(1.55f, 1.35f, 0.78f);
    glPopMatrix();

    glColor3f(0.93f, 0.85f, 0.16f);
    TexturedBall(-0.42f, 2.12f, 0.35f, 0.48f, 0.36f, 0.32f);
    TexturedBall(0.42f, 2.12f, 0.35f, 0.48f, 0.36f, 0.32f);
    TexturedBall(-0.16f, 1.62f, 0.36f, 0.18f, 0.22f, 0.16f);
    TexturedBall(0.16f, 1.62f, 0.36f, 0.18f, 0.22f, 0.16f);

    // hole 
    glColor3f(0.55f, 0.62f, 0.12f);
    Disk(-0.56f, 2.10f, 0.72f, 0.11f, 0.14f);
    Disk(0.32f, 2.02f, 0.72f, 0.13f, 0.10f);
    Disk(-0.22f, 1.44f, 0.45f, 0.08f, 0.07f);
    Disk(0.48f, 1.56f, 0.42f, 0.09f, 0.08f);

    // head and blue rabta
    glColor3f(0.98f, 0.92f, 0.20f);
    glPushMatrix();
    glTranslatef(0.0f, 3.05f, 0.05f);
    TexturedBox(1.18f, 1.05f, 0.92f);
    glPopMatrix();

    glColor3f(0.10f, 0.30f, 0.75f);
    glPushMatrix();
    glTranslatef(0.0f, 3.48f, 0.05f);
    TexturedBox(1.24f, 0.18f, 0.98f);
    glPopMatrix();

    // face
    float faceZ = 0.52f;

    // eyes
    glColor3f(1.0f, 1.0f, 1.0f);
    Disk(-0.24f, 3.22f, faceZ, 0.18f, 0.20f);
    Disk(0.24f, 3.22f, faceZ, 0.18f, 0.20f);

    // blue eyes
    glColor3f(0.08f, 0.55f, 0.90f);
    Disk(-0.24f, 3.21f, faceZ + 0.01f, 0.08f, 0.09f);
    Disk(0.24f, 3.21f, faceZ + 0.01f, 0.08f, 0.09f);

    //center eyes
    glColor3f(0.04f, 0.04f, 0.05f);
    Disk(-0.24f, 3.21f, faceZ + 0.02f, 0.04f, 0.04f);
    Disk(0.24f, 3.21f, faceZ + 0.02f, 0.04f, 0.04f);

    //hoajb
    glColor3f(0.06f, 0.06f, 0.08f);
    glLineWidth(3.5f);
    glBegin(GL_LINES);
    glVertex3f(-0.42f, 3.42f, faceZ + 0.02f); glVertex3f(-0.06f, 3.28f, faceZ + 0.02f);
    glVertex3f(0.42f, 3.42f, faceZ + 0.02f); glVertex3f(0.06f, 3.28f, faceZ + 0.02f);
    glEnd();

    // nose
    glColor3f(0.95f, 0.87f, 0.15f);
    TexturedBall(-0.02f, 3.07f, faceZ + 0.06f, 0.08f, 0.07f, 0.14f);

    // red namach
    glColor3f(0.85f, 0.15f, 0.12f);
    Disk(-0.43f, 3.05f, faceZ + 0.01f, 0.025f, 0.025f);
    Disk(-0.48f, 2.98f, faceZ + 0.01f, 0.025f, 0.025f);
    Disk(0.43f, 3.05f, faceZ + 0.01f, 0.025f, 0.025f);
    Disk(0.48f, 2.98f, faceZ + 0.01f, 0.025f, 0.025f);

    // mouth
    glColor3f(0.32f, 0.05f, 0.08f);
    glPushMatrix();
    glTranslatef(0.0f, 2.83f, faceZ + 0.01f);
    TexturedBox(0.46f, 0.24f, 0.03f);
    glPopMatrix();

    glColor3f(1.0f, 1.0f, 1.0f);
    glPushMatrix();
    glTranslatef(-0.10f, 2.90f, faceZ + 0.025f);
    TexturedBox(0.11f, 0.10f, 0.02f);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.10f, 2.90f, faceZ + 0.025f);
    TexturedBox(0.11f, 0.10f, 0.02f);
    glPopMatrix();

    //  arm
    for (int side = -1; side <= 1; side += 2)
    {
        float elbowX = side * 1.55f;
        float elbowY = 2.05f + up * 1.25f;

        glColor3f(0.98f, 0.92f, 0.20f);
        for (int i = 0; i <= 8; i++)
        {
            float t = i / 8.0f;
            float bulge = 0.24f + 0.18f * sinf(t * PI);
            TexturedBall(
                side * 0.82f + (elbowX - side * 0.82f) * t,
                2.40f + (elbowY - 2.40f) * t,
                0.15f * t,
                bulge, bulge, bulge
            );
            TexturedBall(
                elbowX + (side * 1.25f - elbowX) * t,
                elbowY + (barY - elbowY) * t,
                0.15f + 0.35f * t,
                0.19f, 0.19f, 0.19f
            );
        }

        glColor3f(0.55f, 0.62f, 0.12f);
        Disk(side * 1.20f, 2.25f + up * 0.6f, 0.44f, 0.09f, 0.08f);
    }

    // bar
    glPushMatrix();
    glTranslatef(0.0f, barY, 0.5f);
    Barbell(4.2f, 0.65f);
    glPopMatrix();

    glPopMatrix();
    glPopAttrib();
}

void JellyfishField::DrawModel() const
{
    if (!modelTried)
    {
        modelTried = true;
        if (FileExists(MODEL_FILE))
        {
            model = new Model_3DS();
            model->Load(MODEL_FILE);

            if (FileExists(TEXTURE_FILE))
                for (int i = 0; i < model->numMaterials; i++)
                {
                    model->Materials[i].tex.Load(TEXTURE_FILE);
                    model->Materials[i].textured = true;
                }

            float minY = 1e9f, maxY = -1e9f;
            float t = MODEL_TILT * PI / 180.0f;
            for (int i = 0; i < model->numObjects; i++)
                for (int j = 0; j < model->Objects[i].numMatFaces; j++)
                    for (int k = 0; k < model->Objects[i].MatFaces[j].numSubFaces; k++)
                    {
                        int v = model->Objects[i].MatFaces[j].subFaces[k];
                        float* p = &model->Objects[i].Vertexes[v * 3];
                        float y = p[1] * cosf(t) - p[2] * sinf(t);
                        if (y < minY) minY = y;
                        if (y > maxY) maxY = y;
                    }
            if (maxY > minY)
            {
                modelScale = MODEL_HEIGHT / (maxY - minY);
                modelMinY = minY;
            }
        }
    }
    if (!model) return;

    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glPushClientAttrib(GL_CLIENT_VERTEX_ARRAY_BIT);

    const float spots[4][4] = {
        {  6.0f,  1.8f, 1.0f, 1.0f },
        { -6.0f,  1.8f, 1.0f, 0.7f },
        {  7.0f, -5.0f, 0.9f, 1.4f },
        { -7.0f, -5.0f, 1.5f, 1.0f }
    };

    glEnable(GL_NORMALIZE);
    model->rot.x = MODEL_TILT;
    model->scale = modelScale;
    model->pos.x = 0.0f;
    model->pos.y = -modelMinY * modelScale;
    model->pos.z = 0.0f;

    for (int i = 0; i < 4; i++)
    {
        glPushMatrix();
        glTranslatef(GYM_X + spots[i][0], 0.3f, GYM_Z + spots[i][1]);
        glScalef(spots[i][2], spots[i][3], spots[i][2]);
        model->Draw();
        glPopMatrix();
    }

    glPopClientAttrib();
    glPopAttrib();
}
//======
// grass
void JellyfishField::DrawGrass(bool nightMode) const
{
    if (nightMode) glColor3f(0.08f, 0.35f, 0.20f);
    else           glColor3f(0.20f, 0.55f, 0.18f);

    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < GRASS; i++)
    {
        float x = grass[i][0], z = grass[i][1], h = grass[i][2];
        float sway = sinf(time * 1.5f + x + z) * 0.15f;
        float ground = Height(x, z);
        if (NearGym(x, z)) continue;
        if (x > -45.0f && fabsf(z - CENTER_Z) < 4.5f) continue;

        for (int b = -1; b <= 1; b++)
        {
            float bx = x + b * 0.15f;
            glVertex3f(bx - 0.07f, ground, z);
            glVertex3f(bx + 0.07f, ground, z);
            glVertex3f(bx + b * 0.2f + sway, ground + h, z);
        }
    }
    glEnd();
}
  //===============
 //Jellyfish
//=================
void JellyfishField::DrawJellyfish(const Jellyfish& j, bool nightMode) const
{
    float t = time * 2.0f * j.speed + j.phase;
    float pulse = sinf(t) * 0.12f;

    glPushMatrix();
    glTranslatef(j.x + sinf(time * 0.3f + j.phase) * 1.2f,
        j.y + sinf(t - 1.0f) * 0.35f,
        j.z + cosf(time * 0.25f + j.phase) * 1.2f);

    if (nightMode) glDisable(GL_LIGHTING);

    glPushMatrix();
    glScalef(1.0f + pulse, 1.0f - pulse, 1.0f + pulse);

    if (j.blue) glColor3f(0.40f, 0.65f, 1.0f);
    else        glColor3f(1.0f, 0.50f, 0.75f);
    DomePatch(j.size, 0.0f, 2.0f * PI, 0.0f, PI * 0.55f, 20, 7);

    if (j.blue) glColor3f(0.15f, 0.30f, 0.80f);
    else        glColor3f(0.80f, 0.15f, 0.50f);
    for (int s = 0; s < 5; s++)
    {
        float a = s * 2.0f * PI / 5.0f;
        DomePatch(j.size * 1.02f, a, a + 0.45f, 0.65f, 1.05f, 4, 3);
    }
    glPopMatrix();

    if (j.blue) glColor3f(0.35f, 0.55f, 0.95f);
    else        glColor3f(0.95f, 0.40f, 0.68f);

    glDisable(GL_LIGHTING);
    glLineWidth(3.0f);
    for (int k = 0; k < 7; k++)
    {
        float a = k * 2.0f * PI / 7.0f;

        glBegin(GL_LINE_STRIP);
        for (int p = 0; p <= 10; p++)
        {
            float d = p / 10.0f;
            float wave = sinf(t * 1.5f - d * 7.0f + k) * 0.18f * d * j.size;
            glVertex3f(cosf(a) * j.size * 0.6f + wave,
                -d * j.size * 2.2f,
                sinf(a) * j.size * 0.6f + wave);
        }
        glEnd();
    }
    glEnable(GL_LIGHTING);

    glPopMatrix();
}
// sound intro
void JellyfishField::UpdateIntroSound(float camX, float camZ, bool inGym) const
{
    float fx = (camX - CENTER_X) / RADIUS_X;
    float fz = (camZ - CENTER_Z) / RADIUS_Z;
    bool inField = fx * fx + fz * fz < 1.0f;

    if (inField && !inGym)
    {
        DWORD now = GetTickCount();
        if (!introActive || now - introStart >= INTRO_PERIOD_MS)
        {
            PlayWav("JellyfishField\\sounds\\intro.wav", "fieldIntro");
            introStart = now;
            introActive = true;
        }
    }
    else if (introActive)
    {
        mciSendStringA("stop fieldIntro", NULL, 0, NULL);
        introActive = false;
    }
}

void JellyfishField::Draw(bool nightMode) const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);

    glEnable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);

    if (staticList == 0)
    {
        staticList = glGenLists(1);
        glNewList(staticList, GL_COMPILE);
        DrawGround();
        DrawRocks();
        DrawCorals();
        DrawGym();
        glEndList();
    }
    glCallList(staticList);
    DrawSign();

    float m[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, m);
    float camX = -(m[0] * m[12] + m[1] * m[13] + m[2] * m[14]);
    float camZ = -(m[8] * m[12] + m[9] * m[13] + m[10] * m[14]);
    float dx = camX - GYM_X, dz = camZ - GYM_Z;
    listenerNear = fabsf(dx) < 9.0f && fabsf(dz) < 7.0f;

    float vx = dx, vz = dz - 1.8f;
    bool close = vx * vx + vz * vz < 7.0f * 7.0f;
    if (close && !greeted) PlayWav("JellyfishField\\sounds\\muscles.wav", "gymVoice");
    greeted = close;

    UpdateIntroSound(camX, camZ, close || listenerNear);

    DrawAthlete();
    DrawModel();

    DrawGrass(nightMode);

    for (int i = 0; i < COUNT; i++)
        DrawJellyfish(jellies[i], nightMode);

    glPopAttrib();
}
static bool InRockWall(float x, float z)
{
    if (x > CENTER_X && fabsf(z - CENTER_Z) < GATE_HALF) return false;

    float ox = (x - CENTER_X) / (RADIUS_X + 1.0f), oz = (z - CENTER_Z) / (RADIUS_Z + 1.0f);
    float ix = (x - CENTER_X) / (RADIUS_X - 3.0f), iz = (z - CENTER_Z) / (RADIUS_Z - 3.0f);
    return ox * ox + oz * oz < 1.0f && ix * ix + iz * iz > 1.0f;
}

static bool Near(float x, float z, float cx, float cz, float hx, float hz)
{
    return fabsf(x - cx) < hx && fabsf(z - cz) < hz;
}

static bool JellyBlocked(float x, float z)
{
    if (InRockWall(x, z)) return true;
    if (Near(x, z, SIGN_X, CENTER_Z + SIGN_OFFSET_Z, 0.5f, 1.6f)) return true;

    float gx = x - GYM_X, gz = z - GYM_Z;

    for (int i = 0; i < 3; i++)                                 // barbell racks
        if (Near(gx, gz, -5.5f + i * 5.5f, -2.0f, 2.2f, 0.7f)) return true;
    if (Near(gx, gz, 0.0f, 4.5f, 6.9f, 0.6f)) return true;      // small weights
    if (Near(gx, gz, -8.5f, 6.5f, 0.5f, 0.5f)) return true;     // posts
    if (Near(gx, gz, 8.5f, 6.5f, 0.5f, 0.5f)) return true;
    if (Near(gx, gz, 0.0f, 1.8f, 1.0f, 0.9f)) return true;      // athlete

    const float larry[4][2] = { {6, 1.8f}, {-6, 1.8f}, {7, -5}, {-7, -5} };
    for (int i = 0; i < 4; i++)
        if (Near(gx, gz, larry[i][0], larry[i][1], 0.9f, 0.9f)) return true;

    for (int i = 0; i < 24; i++)                                // inner rocks
    {
        float a = Noise(i, 66.6f) * 2.0f * PI;
        float d = 0.2f + Noise(i, 19.19f) * 0.6f;
        float rx = CENTER_X + cosf(a) * d * RADIUS_X;
        float rz = CENTER_Z + sinf(a) * d * RADIUS_Z;
        if (NearGym(rx, rz)) continue;
        float r = 0.6f + Noise(i, 73.3f);
        if (Near(x, z, rx, rz, r, r)) return true;
    }
    return false;
}

void JellyfishField::Collide(float oldX, float oldZ, float& x, float& z) const
{
    if (JellyBlocked(oldX, oldZ)) return;
    if (JellyBlocked(x, oldZ)) x = oldX;
    if (JellyBlocked(x, z))    z = oldZ;
}

static unsigned int MakeSignTexture()
{
    const int W = 512, H = 256;

    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = W;
    info.bmiHeader.biHeight = H;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;

    void* bits = NULL;
    HDC dc = CreateCompatibleDC(NULL);
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, NULL, 0);
    HGDIOBJ oldBitmap = SelectObject(dc, bitmap);

    RECT area = { 0, 0, W, H };
    HBRUSH wood = CreateSolidBrush(RGB(150, 100, 52));
    FillRect(dc, &area, wood);
    DeleteObject(wood);

    HPEN leg = CreatePen(PS_SOLID, 9, RGB(240, 130, 190));
    HGDIOBJ oldPen = SelectObject(dc, leg);
    for (int x = 55; x <= 145; x += 30)
    {
        POINT p[4] = { { x, 115 }, { x - 24, 150 }, { x + 24, 185 }, { x, 225 } };
        PolyBezier(dc, p, 4);
    }
    HBRUSH head = CreateSolidBrush(RGB(255, 165, 210));
    HGDIOBJ oldBrush = SelectObject(dc, head);
    Pie(dc, 30, 35, 170, 195, 170, 115, 30, 115);

    HBRUSH eye = CreateSolidBrush(RGB(60, 30, 70));
    SelectObject(dc, eye);
    SelectObject(dc, GetStockObject(NULL_PEN));
    Ellipse(dc, 72, 75, 88, 95);
    Ellipse(dc, 112, 75, 128, 95);

    HFONT font = CreateFontW(72, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Arial");
    HGDIOBJ oldFont = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(255, 240, 190));
    RECT line1 = { 190, 40, W, 130 };
    RECT line2 = { 190, 125, W, 215 };
    DrawTextW(dc, L"Jellyfish", -1, &line1, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DrawTextW(dc, L"Field", -1, &line2, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    GdiFlush();

    static unsigned char rgb[W * H * 3];
    const unsigned char* src = (const unsigned char*)bits;
    for (int i = 0; i < W * H; i++)
    {
        rgb[i * 3 + 0] = src[i * 4 + 2];
        rgb[i * 3 + 1] = src[i * 4 + 1];
        rgb[i * 3 + 2] = src[i * 4 + 0];
    }

    unsigned int texture = 0;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, W, H, 0, GL_RGB, GL_UNSIGNED_BYTE, rgb);

    SelectObject(dc, oldFont);
    SelectObject(dc, oldPen);
    SelectObject(dc, oldBrush);
    SelectObject(dc, oldBitmap);
    DeleteObject(font);
    DeleteObject(leg);
    DeleteObject(head);
    DeleteObject(eye);
    DeleteObject(bitmap);
    DeleteDC(dc);
    return texture;
}

void JellyfishField::DrawSign() const
{
    static unsigned int texture = 0;
    const float X = SIGN_X, Z = CENTER_Z + SIGN_OFFSET_Z;
    const float z1 = Z - 1.4f, z2 = Z + 1.4f;
    const float y1 = 1.1f, y2 = 2.5f;

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    if (texture == 0) texture = MakeSignTexture();

    glDisable(GL_TEXTURE_2D);
    glColor3f(0.40f, 0.25f, 0.12f);
    static GLUquadric* q = gluNewQuadric();
    glPushMatrix();
    glTranslatef(X, 0.0f, Z);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(q, 0.14, 0.14, y1 + 0.1f, 10, 1);
    glPopMatrix();

    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);

    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex3f(X + 0.16f, y1, z2);
    glTexCoord2f(1, 0); glVertex3f(X + 0.16f, y1, z1);
    glTexCoord2f(1, 1); glVertex3f(X + 0.16f, y2, z1);
    glTexCoord2f(0, 1); glVertex3f(X + 0.16f, y2, z2);
    glTexCoord2f(0, 0); glVertex3f(X - 0.16f, y1, z1);
    glTexCoord2f(1, 0); glVertex3f(X - 0.16f, y1, z2);
    glTexCoord2f(1, 1); glVertex3f(X - 0.16f, y2, z2);
    glTexCoord2f(0, 1); glVertex3f(X - 0.16f, y2, z1);
    glEnd();

    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glPopAttrib();
}

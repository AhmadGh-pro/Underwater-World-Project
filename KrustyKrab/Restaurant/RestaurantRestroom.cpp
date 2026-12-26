#include <windows.h>
#include <gl.h>
#include <math.h>

#include "RestaurantRestroom.h"
#include "KrustyKrabLayout.h"
#include "WoodGeometry.h"

static const float PI = 3.14159265f;

// ---------- Placement (change these to move things) ----------
static const float WALL_X      = 4.60f;    // face of the kitchen divider
static const float SINK_Z      = -2.60f;
static const float CURTAIN_Z   = -3.60f;
static const float STALL_Z     = -4.40f;   // front of the toilet stall
static const float STALL_DOOR_X = 6.20f;
static const float MIRROR_Y    = 1.80f;
static const float MIRROR_R    = 0.40f;

// Vertical or tapered tube between two heights.
static void Tube(float x, float z, float y1, float r1, float y2, float r2)
{
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= 24; i++)
    {
        const float a = i * 2.0f * PI / 24;
        glNormal3f(cosf(a), 0.0f, sinf(a));
        glVertex3f(x + cosf(a) * r2, y2, z + sinf(a) * r2);
        glVertex3f(x + cosf(a) * r1, y1, z + sinf(a) * r1);
    }
    glEnd();
}

// Flat horizontal disc.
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

// Disc on the wall, facing +X.
static void WallDisc(float x, float y, float z, float r)
{
    glNormal3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(x, y, z);
    for (int i = 0; i <= 40; i++)
    {
        const float a = i * 2.0f * PI / 40;
        glVertex3f(x, y + sinf(a) * r, z - cosf(a) * r);
    }
    glEnd();
}

// Ring on the wall with alternating colors (rope, life ring).
static void WallRing(float x, float y, float z, float radius, float thick,
                     int bands, const float c1[3], const float c2[3])
{
    const int AROUND = 64, SIDE = 10;

    for (int i = 0; i < AROUND; i++)
    {
        glColor3fv((i * bands / AROUND) % 2 ? c2 : c1);
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= SIDE; j++)
        {
            const float b = j * 2.0f * PI / SIDE;
            for (int k = 1; k >= 0; k--)
            {
                const float a = (i + k) * 2.0f * PI / AROUND;
                const float r = radius + cosf(b) * thick;

                glNormal3f(sinf(b), sinf(a) * cosf(b), cosf(a) * cosf(b));
                glVertex3f(x + sinf(b) * thick,
                           y + sinf(a) * r,
                           z + cosf(a) * r);
            }
        }
        glEnd();
    }
}

static void SetupFlatColors()
{
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);
}

void RestaurantRestroom::Draw(
    const RestaurantTextures& textures, float stallAngle) const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    SetupFlatColors();

    DrawSink();
    DrawMirrorFrame();
    DrawCurtain();
    DrawToilet();
    DrawStall(textures.woodPillars, stallAngle);

    glPopAttrib();
}

// Red-brown pipe basin with two blue taps.
void RestaurantRestroom::DrawSink() const
{
    const float x = WALL_X + 0.34f;

    glColor3f(0.56f, 0.17f, 0.12f);
    Tube(x, SINK_Z, 0.80f, 0.17f, 1.15f, 0.30f);       // basin
    Tube(x, SINK_Z, 1.15f, 0.34f, 1.23f, 0.34f);       // rim
    Tube(x, SINK_Z, 0.45f, 0.13f, 0.80f, 0.13f);       // drain pipe
    Tube(x, SINK_Z, 0.40f, 0.17f, 0.50f, 0.17f);       // joint

    // Pipe going back into the wall.
    glPushMatrix();
    glTranslatef(x, 0.43f, SINK_Z);
    glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
    Tube(0.0f, 0.0f, 0.0f, 0.13f, x - WALL_X, 0.13f);
    glPopMatrix();

    glColor3f(0.30f, 0.08f, 0.06f);
    Cap(x, 1.20f, SINK_Z, 0.33f);
    glColor3f(0.45f, 0.75f, 0.90f);
    Cap(x, 1.21f, SINK_Z, 0.26f);                      // water

    // Taps.
    glColor3f(0.12f, 0.28f, 0.80f);
    for (int side = -1; side <= 1; side += 2)
    {
        const float z = SINK_Z + side * 0.24f;
        Tube(WALL_X + 0.10f, z, 1.24f, 0.03f, 1.40f, 0.03f);
        Tube(WALL_X + 0.10f, z, 1.40f, 0.08f, 1.44f, 0.08f);
        Cap(WALL_X + 0.10f, 1.44f, z, 0.08f);
    }
}

void RestaurantRestroom::DrawMirrorFrame() const
{
    const float light[3] = { 0.85f, 0.88f, 0.70f };
    const float dark[3]  = { 0.35f, 0.50f, 0.38f };

    WallRing(WALL_X + 0.03f, MIRROR_Y, SINK_Z, MIRROR_R + 0.04f, 0.055f,
             32, light, dark);
}

// Cloth hanging on the wall with a life ring on it.
void RestaurantRestroom::DrawCurtain() const
{
    const float x = WALL_X + 0.02f;

    glColor3f(0.93f, 0.85f, 0.66f);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x, 0.45f, CURTAIN_Z + 0.42f);
    glVertex3f(x, 0.45f, CURTAIN_Z - 0.42f);
    glVertex3f(x, 2.45f, CURTAIN_Z - 0.34f);
    glVertex3f(x, 2.45f, CURTAIN_Z + 0.34f);
    glEnd();

    const float red[3]   = { 0.85f, 0.16f, 0.10f };
    const float white[3] = { 0.95f, 0.93f, 0.85f };

    WallRing(x + 0.08f, 1.45f, CURTAIN_Z, 0.26f, 0.075f, 8, red, white);
}

// Wooden stall: two side posts and two half-height doors.
void RestaurantRestroom::DrawStall(int woodTexture, float angle) const
{
    const float doorHalf = 0.62f;
    const float left = STALL_DOOR_X - doorHalf;
    const float right = STALL_DOOR_X + doorHalf;
    const float z1 = STALL_Z - 0.06f, z2 = STALL_Z + 0.06f;

    // Fixed wooden panels beside the doors and the posts.
    WoodGeometry::DrawTexturedPillarBox(
        WALL_X, 0.08f, z1,   left - 0.10f, 2.30f, z2, woodTexture, 0.50f);
    WoodGeometry::DrawTexturedPillarBox(
        right + 0.10f, 0.08f, z1,   7.64f, 2.30f, z2, woodTexture, 0.50f);
    WoodGeometry::DrawTexturedPillarBox(
        left - 0.10f, 0.08f, z1 - 0.02f,   left, 2.55f, z2 + 0.02f,
        woodTexture, 0.50f);
    WoodGeometry::DrawTexturedPillarBox(
        right, 0.08f, z1 - 0.02f,   right + 0.10f, 2.55f, z2 + 0.02f,
        woodTexture, 0.50f);

    // Two swinging doors with a wavy top edge.
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
    glBindTexture(GL_TEXTURE_2D, woodTexture);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glColor3f(1.0f, 0.92f, 0.72f);
    glNormal3f(0.0f, 0.0f, 1.0f);

    for (int door = 0; door < 2; door++)
    {
        const float start = left + door * doorHalf + 0.02f;
        const float width = doorHalf - 0.04f;

        // Each leaf swings outward (+Z) around the edge next to its post.
        const float hinge = (door == 0) ? left : right;

        glPushMatrix();
        glTranslatef(hinge, 0.0f, STALL_Z);
        glRotatef((door == 0) ? -angle : angle, 0.0f, 1.0f, 0.0f);
        glTranslatef(-hinge, 0.0f, -STALL_Z);

        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= 12; i++)
        {
            const float t = i / 12.0f;
            const float x = start + width * t;
            // Higher next to the post, lower in the middle.
            const float s = (door == 0) ? t : 1.0f - t;
            const float top = 1.72f + 0.26f * cosf(s * PI * 0.5f);

            glTexCoord2f(x * 0.9f, top * 0.5f);
            glVertex3f(x, top, STALL_Z);
            glTexCoord2f(x * 0.9f, 0.50f * 0.5f);
            glVertex3f(x, 0.50f, STALL_Z);
        }
        glEnd();
        glPopMatrix();
    }

    glPopAttrib();
}

void RestaurantRestroom::DrawToilet() const
{
    const float x = STALL_DOOR_X, z = -5.20f;

    glColor3f(0.92f, 0.94f, 0.95f);
    Tube(x, z, 0.08f, 0.17f, 0.35f, 0.14f);
    Tube(x, z, 0.35f, 0.14f, 0.62f, 0.30f);
    Cap(x, 0.62f, z, 0.30f);
    glColor3f(0.45f, 0.75f, 0.90f);
    Cap(x, 0.625f, z, 0.20f);
    glColor3f(0.85f, 0.87f, 0.90f);
    Tube(x, z - 0.36f, 0.55f, 0.20f, 1.20f, 0.20f);    // water tank
    Cap(x, 1.20f, z - 0.36f, 0.20f);
}

bool RestaurantRestroom::BeginMirror() const
{
    // Find the camera position in restaurant coordinates.
    float m[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, m);
    const float ex = -(m[0] * m[12] + m[1] * m[13] + m[2] * m[14]);
    const float ez = -(m[8] * m[12] + m[9] * m[13] + m[10] * m[14]);

    const float mirrorX = WALL_X + 0.02f;
    const float dx = ex - mirrorX, dz = ez - SINK_Z;

    GLint stencilBits = 0;
    glGetIntegerv(GL_STENCIL_BITS, &stencilBits);

    const bool visible = dx > 0.0f && dx * dx + dz * dz < 80.0f;

    glPushAttrib(GL_ALL_ATTRIB_BITS);
    SetupFlatColors();

    // Without a stencil buffer (or far away) show plain glass.
    if (!visible || stencilBits == 0)
    {
        glColor3f(0.55f, 0.72f, 0.80f);
        WallDisc(mirrorX, MIRROR_Y, SINK_Z, MIRROR_R);
        glPopAttrib();
        return false;
    }

    // 1. Mark the visible mirror pixels in the stencil buffer.
    glClearStencil(0);
    glStencilMask(0xFF);
    glClear(GL_STENCIL_BUFFER_BIT);
    glEnable(GL_STENCIL_TEST);
    glStencilFunc(GL_ALWAYS, 1, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    glDepthMask(GL_FALSE);
    WallDisc(mirrorX, MIRROR_Y, SINK_Z, MIRROR_R);

    // 2. Reset the depth inside the mirror only.
    glStencilFunc(GL_EQUAL, 1, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_ALWAYS);
    glDepthRange(1.0, 1.0);
    WallDisc(mirrorX, MIRROR_Y, SINK_Z, MIRROR_R);
    glDepthRange(0.0, 1.0);
    glDepthFunc(GL_LEQUAL);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

    // 3. Draw the background of the reflection.
    glPushMatrix();

    // Keep only what ends up behind the mirror plane.
    const GLdouble plane[4] = { -1.0, 0.0, 0.0, mirrorX };
    glClipPlane(GL_CLIP_PLANE0, plane);
    glEnable(GL_CLIP_PLANE0);

    // Reflect the world around the plane x = mirrorX.
    glTranslatef(mirrorX, 0.0f, 0.0f);
    glScalef(-1.0f, 1.0f, 1.0f);
    glTranslatef(-mirrorX, 0.0f, 0.0f);
    glFrontFace(GL_CW);

    return true;
}

void RestaurantRestroom::EndMirror() const
{
    glPopMatrix();
    glFrontFace(GL_CCW);
    glDisable(GL_CLIP_PLANE0);

    const float mirrorX = WALL_X + 0.02f;

    // Put back the depth of the mirror surface.
    glDisable(GL_TEXTURE_2D);
    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    glDepthFunc(GL_ALWAYS);
    glDepthMask(GL_TRUE);
    WallDisc(mirrorX, MIRROR_Y, SINK_Z, MIRROR_R);
    glDepthFunc(GL_LEQUAL);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

    // A light blue tint so it looks like glass.
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.65f, 0.85f, 0.95f, 0.14f);
    WallDisc(mirrorX + 0.002f, MIRROR_Y, SINK_Z, MIRROR_R);

    glPopAttrib();     // saved in BeginMirror()
}

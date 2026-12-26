#include <windows.h>
#include <gl.h>

#include "RestaurantCashierArea.h"
#include "KrustyKrabLayout.h"
#include "../texture.h"

// ---------- Placement (change these to move things) ----------
static const float SQUIDWARD_Z      = 1.3;
static const float SQUIDWARD_HEIGHT = 2.00f;
static const float REGISTER_Z       = 2.37f;
static const float REGISTER_HEIGHT  = 0.75f;
static const float SHELF_TOP_Y      = 1.30f;
static const float SIGN_Z           = 2.00f;
static const float SIGN_BOTTOM_Y = 2.75f;
static const float SIGN_WIDTH       = 1.80f;
static const float SIGN_HEIGHT   =1.25f;
static const float CEILING_Y        = 5.62f;   // roof height above SIGN_Z

// One textured quad; corners counter-clockwise.
static void Quad(
    float x1, float y1, float z1, float u1, float v1,
    float x2, float y2, float z2, float u2, float v2,
    float x3, float y3, float z3, float u3, float v3,
    float x4, float y4, float z4, float u4, float v4)
{
    glBegin(GL_QUADS);
    glTexCoord2f(u1, v1); glVertex3f(x1, y1, z1);
    glTexCoord2f(u2, v2); glVertex3f(x2, y2, z2);
    glTexCoord2f(u3, v3); glVertex3f(x3, y3, z3);
    glTexCoord2f(u4, v4); glVertex3f(x4, y4, z4);
    glEnd();
}

void RestaurantCashierArea::Initialize()
{
    squidward.Load("models/Cashier", "squidward.mdl");
    cashRegister.Load("models/Cashier", "register.mdl");

    char signPath[] = "models/Cashier/cashier_sign.bmp";
    signTexture = LoadTexture(signPath);
}

void RestaurantCashierArea::Draw(const RestaurantTextures& textures) const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
    glDisable(GL_CULL_FACE);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glColor3f(1.0f, 1.0f, 1.0f);

    DrawWindowFrame(textures.door);
    DrawRegisterShelf(textures.woodPillars);
    DrawHangingSign();

    glPopAttrib();

    const float x = KrustyKrabLayout::CASHIER_CENTER_X;

    // Squidward stands inside the boat, facing the entrance.
    squidward.Draw(x, KrustyKrabLayout::CASHIER_INNER_FLOOR_Y, SQUIDWARD_Z,
                   0.0f, SQUIDWARD_HEIGHT);

    // The register keys face Squidward.
    cashRegister.Draw(x, SHELF_TOP_Y, REGISTER_Z, 180.0f, REGISTER_HEIGHT);
}

// Riveted blue frame cut from the side of the door picture.
void RestaurantCashierArea::DrawWindowFrame(int doorTexture) const
{
    const float cx = KrustyKrabLayout::KITCHEN_HATCH_CENTER_X;
    const float in = KrustyKrabLayout::KITCHEN_HATCH_HALF_WIDTH;
    const float out = in + 0.17f;
    const float bottom = KrustyKrabLayout::KITCHEN_HATCH_BOTTOM_Y;
    const float top = KrustyKrabLayout::KITCHEN_HATCH_TOP_Y;
    const float outerTop = top + 0.17f;
    const float z = KrustyKrabLayout::ROOM_PARTITION_FRONT_Z + 0.03f;

    // The strip with rivets inside door.bmp.
    const float uOuter = 0.146f, uInner = 0.239f;
    const float v0 = 0.130f, v1 = 0.579f;

    glBindTexture(GL_TEXTURE_2D, doorTexture);
    glNormal3f(0.0f, 0.0f, 1.0f);

    // Left side
    Quad(cx - out, bottom, z, uOuter, v0,   cx - in, bottom, z, uInner, v0,
         cx - in,  top,    z, uInner, v1,   cx - out, top,   z, uOuter, v1);
    // Right side (mirrored)
    Quad(cx + in,  bottom, z, uInner, v0,   cx + out, bottom, z, uOuter, v0,
         cx + out, top,    z, uOuter, v1,   cx + in,  top,    z, uInner, v1);
    // Top (the same strip turned sideways)
    Quad(cx - out, outerTop, z, uOuter, v0, cx - out, top,    z, uInner, v0,
         cx + out, top,      z, uInner, v1, cx + out, outerTop, z, uOuter, v1);
}

// Wooden board across the boat that carries the register.
void RestaurantCashierArea::DrawRegisterShelf(int woodTexture) const
{
    const float x = 0.98f;
    const float y1 = SHELF_TOP_Y - 0.08f, y2 = SHELF_TOP_Y;
    const float z1 = REGISTER_Z - 0.30f, z2 = REGISTER_Z + 0.30f;

    glBindTexture(GL_TEXTURE_2D, woodTexture);

    glNormal3f(0.0f, 1.0f, 0.0f);
    Quad(-x, y2, z2, 0, 0,  x, y2, z2, 2, 0,  x, y2, z1, 2, 1,  -x, y2, z1, 0, 1);
    glNormal3f(0.0f, 0.0f, 1.0f);
    Quad(-x, y1, z2, 0, 0,  x, y1, z2, 2, 0,  x, y2, z2, 2, 0.1f,  -x, y2, z2, 0, 0.1f);
    glNormal3f(0.0f, 0.0f, -1.0f);
    Quad(x, y1, z1, 0, 0,  -x, y1, z1, 2, 0,  -x, y2, z1, 2, 0.1f,  x, y2, z1, 0, 0.1f);
}

// "CASHIER" board hanging from the roof on two ropes.
void RestaurantCashierArea::DrawHangingSign() const
{
    const float x = SIGN_WIDTH * 0.5f;
    const float y1 = SIGN_BOTTOM_Y, y2 = SIGN_BOTTOM_Y + SIGN_HEIGHT;
    const float zf = SIGN_Z + 0.03f, zb = SIGN_Z - 0.03f;

    glBindTexture(GL_TEXTURE_2D, signTexture);

    // Readable from both sides.
    glNormal3f(0.0f, 0.0f, 1.0f);
    Quad(-x, y1, zf, 0, 0,  x, y1, zf, 1, 0,  x, y2, zf, 1, 1,  -x, y2, zf, 0, 1);
    glNormal3f(0.0f, 0.0f, -1.0f);
    Quad(x, y1, zb, 0, 0,  -x, y1, zb, 1, 0,  -x, y2, zb, 1, 1,  x, y2, zb, 0, 1);

    glDisable(GL_TEXTURE_2D);

    // Dark green edge around the board.
    glColor3f(0.09f, 0.23f, 0.09f);
    glNormal3f(0.0f, 1.0f, 0.0f);
    Quad(-x, y2, zf, 0, 0,  x, y2, zf, 0, 0,  x, y2, zb, 0, 0,  -x, y2, zb, 0, 0);
    Quad(-x, y1, zb, 0, 0,  x, y1, zb, 0, 0,  x, y1, zf, 0, 0,  -x, y1, zf, 0, 0);
    glNormal3f(1.0f, 0.0f, 0.0f);
    Quad(x, y1, zf, 0, 0,  x, y1, zb, 0, 0,  x, y2, zb, 0, 0,  x, y2, zf, 0, 0);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    Quad(-x, y1, zb, 0, 0,  -x, y1, zf, 0, 0,  -x, y2, zf, 0, 0,  -x, y2, zb, 0, 0);

    // Two ropes (crossed strips, visible from every side).
    const float ropeX[2] = { -x + 0.20f, x - 0.20f };
    const float r = 0.018f;

    glColor3f(0.66f, 0.50f, 0.26f);
    for (int i = 0; i < 2; i++)
    {
        const float c = ropeX[i];

        glNormal3f(0.0f, 0.0f, 1.0f);
        Quad(c - r, y2, SIGN_Z, 0, 0,  c + r, y2, SIGN_Z, 0, 0,
             c + r, CEILING_Y, SIGN_Z, 0, 0,  c - r, CEILING_Y, SIGN_Z, 0, 0);
        glNormal3f(1.0f, 0.0f, 0.0f);
        Quad(c, y2, SIGN_Z + r, 0, 0,  c, y2, SIGN_Z - r, 0, 0,
             c, CEILING_Y, SIGN_Z - r, 0, 0,  c, CEILING_Y, SIGN_Z + r, 0, 0);
    }

    glColor3f(1.0f, 1.0f, 1.0f);
    glEnable(GL_TEXTURE_2D);
}

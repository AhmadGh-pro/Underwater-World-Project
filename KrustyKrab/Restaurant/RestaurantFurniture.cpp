#include <windows.h>
#include <gl.h>
#include <math.h>

#include "RestaurantFurniture.h"
#include "KrustyKrabLayout.h"

void RestaurantFurniture::Draw() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
    glDisable(GL_CULL_FACE);

    // ---- Staggered layout, like the cartoon ----
    // Stool angles: 0 = right, 90 = front, 180 = left.
    const float two1[] = { 180.0f, 0.0f };
    const float two2[] = { 200.0f, 350.0f };
    const float two3[] = { 180.0f, 30.0f };
    const float three[] = { 185.0f, 345.0f, 55.0f };

    // Left side:   x      z      stools   count
    DrawSet(-4.90f,  4.50f, two1,  2);    // back, near the wall
    DrawSet(-2.90f,  7.70f, three, 3);    // middle, closer to the aisle
    DrawSet(-5.10f, 11.70f, two3,  2);    // front, near the window

    // Right side
    DrawSet( 5.00f,  4.40f, two2,  2);    // back, near the window
    DrawSet( 3.00f,  8.20f, two3,  2);    // middle, closer to the aisle
    DrawSet( 5.10f, 11.80f, two1,  2);    // front

    glPopAttrib();
}

// One table with its barrel stools around it.
void RestaurantFurniture::DrawSet(float x, float z,
    const float angles[], int stoolCount) const
{
    const float STOOL_DISTANCE = 0.90f;
    const float TO_RADIANS = 3.14159265f / 180.0f;

    glPushMatrix();
    glTranslatef(x, KrustyKrabLayout::FLOOR_Y, z);

    DrawTable();

    for (int i = 0; i < stoolCount; i++)
    {
        const float a = angles[i] * TO_RADIANS;
        DrawBarrel(cosf(a) * STOOL_DISTANCE, sinf(a) * STOOL_DISTANCE);
    }

    glPopMatrix();
}

// Vertical tube; different radii make a cone shape.
void RestaurantFurniture::Band(float y1, float r1, float y2, float r2,
                 float red, float green, float blue, bool staves)
{
    const int SEGMENTS = 32;
    const float STEP = 6.2831853f / SEGMENTS;

    // Outward normal of the side, tilted when the radius changes.
    const float height = y2 - y1;
    const float tilt = r1 - r2;

    glBegin(GL_QUADS);
    for (int i = 0; i < SEGMENTS; i++)
    {
        const float a = i * STEP;
        const float b = (i + 1) * STEP;
        // Alternate dark and light planks on the barrels.
        const float k = (staves && (i % 2)) ? 0.80f : 1.0f;

        glColor3f(red * k, green * k, blue * k);
        glNormal3f(cosf(a) * height, tilt, sinf(a) * height);
        glVertex3f(cosf(a) * r1, y1, sinf(a) * r1);
        glNormal3f(cosf(b) * height, tilt, sinf(b) * height);
        glVertex3f(cosf(b) * r1, y1, sinf(b) * r1);
        glVertex3f(cosf(b) * r2, y2, sinf(b) * r2);
        glNormal3f(cosf(a) * height, tilt, sinf(a) * height);
        glVertex3f(cosf(a) * r2, y2, sinf(a) * r2);
    }
    glEnd();
}

// Flat circle facing up.
void RestaurantFurniture::Disc(float y, float radius, float r, float g, float b)
{
    const int SEGMENTS = 32;

    glColor3f(r, g, b);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0.0f, y, 0.0f);
    for (int i = 0; i <= SEGMENTS; i++)
    {
        const float a = i * 6.2831853f / SEGMENTS;
        glVertex3f(cosf(a) * radius, y, -sinf(a) * radius);
    }
    glEnd();
}

// Horizontal wheel handle pointing outward, built from tubes.
void RestaurantFurniture::Handle(float angleDegrees)
{
    glPushMatrix();
    glTranslatef(0.0f, 0.83f, 0.0f);
    glRotatef(angleDegrees, 0.0f, 1.0f, 0.0f);
    glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);   // tube axis now points along +X

    Band(0.78f, 0.045f, 0.92f, 0.045f, 0.62f, 0.05f, 0.08f);   // neck
    Band(0.92f, 0.045f, 0.95f, 0.072f, 0.62f, 0.05f, 0.08f);   // knob
    Band(0.95f, 0.072f, 1.05f, 0.072f, 0.72f, 0.07f, 0.10f);
    Band(1.05f, 0.072f, 1.08f, 0.0f,   0.55f, 0.04f, 0.06f);   // end cap

    glPopMatrix();
}

void RestaurantFurniture::DrawTable() const
{
    // Metal base and pole.
    Band(0.00f, 0.34f, 0.07f, 0.32f, 0.38f, 0.43f, 0.50f);
    Disc(0.07f, 0.32f, 0.48f, 0.54f, 0.62f);
    Band(0.07f, 0.07f, 0.78f, 0.07f, 0.42f, 0.48f, 0.56f);

    // Red wheel rim.
    Disc(0.77f, 0.80f, 0.35f, 0.02f, 0.04f);              // underside
    Band(0.77f, 0.80f, 0.81f, 0.85f, 0.55f, 0.03f, 0.06f);
    Band(0.81f, 0.85f, 0.89f, 0.85f, 0.75f, 0.06f, 0.10f);
    Band(0.89f, 0.85f, 0.91f, 0.81f, 0.85f, 0.10f, 0.14f);

    // Layered top (tiny height steps prevent flickering).
    Disc(0.910f, 0.81f, 0.70f, 0.05f, 0.08f);   // red
    Disc(0.913f, 0.65f, 0.15f, 0.08f, 0.05f);   // dark outline
    Disc(0.916f, 0.63f, 0.98f, 0.82f, 0.22f);   // yellow
    Disc(0.919f, 0.20f, 0.20f, 0.22f, 0.28f);   // dark outline
    Disc(0.922f, 0.18f, 0.55f, 0.62f, 0.72f);   // grey center

    for (int i = 0; i < 8; i++)
        Handle(i * 45.0f);
}

// Wooden barrel stool with two metal hoops.
void RestaurantFurniture::DrawBarrel(float x, float z) const
{
    glPushMatrix();
    glTranslatef(x, 0.0f, z);

    // Bulging wooden body.
    Band(0.00f, 0.23f, 0.15f, 0.28f, 0.72f, 0.43f, 0.12f, true);
    Band(0.15f, 0.28f, 0.30f, 0.30f, 0.76f, 0.46f, 0.13f, true);
    Band(0.30f, 0.30f, 0.45f, 0.28f, 0.76f, 0.46f, 0.13f, true);
    Band(0.45f, 0.28f, 0.58f, 0.23f, 0.72f, 0.43f, 0.12f, true);

    // Metal hoops.
    Band(0.10f, 0.275f, 0.17f, 0.295f, 0.25f, 0.32f, 0.48f);
    Band(0.41f, 0.297f, 0.48f, 0.280f, 0.25f, 0.32f, 0.48f);

    // Lid.
    Disc(0.580f, 0.23f, 0.36f, 0.20f, 0.06f);
    Disc(0.583f, 0.19f, 0.80f, 0.52f, 0.18f);

    glPopMatrix();
}

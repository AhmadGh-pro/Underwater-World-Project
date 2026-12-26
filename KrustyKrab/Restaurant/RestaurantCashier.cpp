#include <windows.h>
#include <gl.h>
#include <cmath>

#include "RestaurantCashier.h"
#include "KrustyKrabLayout.h"

// =====================================================
// Boat profile helpers
// =====================================================
static const int CASHIER_STATION_COUNT = 7;

static float ClampPositive(float value)
{
    return value > 0.0f ? value : 0.0f;
}

// Returns the X half-width of the boat at a longitudinal station.
static float GetBoatHalfWidth(const float widths[], int index)
{
    return widths[index];
}

// =====================================================
// Draw the red lower hull on one side of the boat.
// The lower part is narrower than the gunwale, giving the
// hull a tapered, boat-like cross section.
// =====================================================
static void DrawLowerHullSide(
    float centerX,
    const float zValues[],
    const float widths[],
    bool rightSide,
    float bottomY,
    float waterlineY)
{
    glColor3f(0.72f, 0.12f, 0.10f);

    for (int i = 0; i < CASHIER_STATION_COUNT - 1; ++i)
    {
        float bottomW1 = widths[i] * 0.68f;
        float bottomW2 = widths[i + 1] * 0.68f;
        float upperW1 = widths[i] * 0.84f;
        float upperW2 = widths[i + 1] * 0.84f;

        float sign = rightSide ? 1.0f : -1.0f;
        float nx = rightSide ? 0.92f : -0.92f;

        glBegin(GL_QUADS);
        glNormal3f(nx, 0.25f, 0.0f);

        glVertex3f(centerX + sign * bottomW1, bottomY, zValues[i]);
        glVertex3f(centerX + sign * bottomW2, bottomY, zValues[i + 1]);
        glVertex3f(centerX + sign * upperW2, waterlineY, zValues[i + 1]);
        glVertex3f(centerX + sign * upperW1, waterlineY, zValues[i]);

        glEnd();
    }
}

// =====================================================
// Draw the white upper hull side above the red lower band.
// =====================================================
static void DrawUpperHullSide(
    float centerX,
    const float zValues[],
    const float widths[],
    bool rightSide,
    float waterlineY,
    float topY)
{
    glColor3f(0.88f, 0.91f, 0.90f);

    for (int i = 0; i < CASHIER_STATION_COUNT - 1; ++i)
    {
        float lowerW1 = widths[i] * 0.84f;
        float lowerW2 = widths[i + 1] * 0.84f;
        float upperW1 = widths[i];
        float upperW2 = widths[i + 1];

        float sign = rightSide ? 1.0f : -1.0f;
        float nx = rightSide ? 0.88f : -0.88f;

        glBegin(GL_QUADS);
        glNormal3f(nx, 0.32f, 0.0f);

        glVertex3f(centerX + sign * lowerW1, waterlineY, zValues[i]);
        glVertex3f(centerX + sign * lowerW2, waterlineY, zValues[i + 1]);
        glVertex3f(centerX + sign * upperW2, topY, zValues[i + 1]);
        glVertex3f(centerX + sign * upperW1, topY, zValues[i]);

        glEnd();
    }
}

// =====================================================
// Draw the inner wall surfaces. These make the boat visibly
// hollow from above, rather than a simple solid wedge.
// =====================================================
static void DrawInnerBoatWalls(
    float centerX,
    const float zValues[],
    const float widths[],
    float innerBottomY,
    float innerTopY)
{
    glColor3f(0.72f, 0.67f, 0.52f);

    for (int i = 0; i < CASHIER_STATION_COUNT - 1; ++i)
    {
        float lowerW1 = widths[i] * 0.60f;
        float lowerW2 = widths[i + 1] * 0.60f;
        float upperW1 = ClampPositive(widths[i] - 0.22f);
        float upperW2 = ClampPositive(widths[i + 1] - 0.22f);

        // Inside face of the right gunwale.
        glBegin(GL_QUADS);
        glNormal3f(-1.0f, 0.15f, 0.0f);
        glVertex3f(centerX + upperW1, innerTopY, zValues[i]);
        glVertex3f(centerX + upperW2, innerTopY, zValues[i + 1]);
        glVertex3f(centerX + lowerW2, innerBottomY, zValues[i + 1]);
        glVertex3f(centerX + lowerW1, innerBottomY, zValues[i]);
        glEnd();

        // Inside face of the left gunwale.
        glBegin(GL_QUADS);
        glNormal3f(1.0f, 0.15f, 0.0f);
        glVertex3f(centerX - upperW1, innerTopY, zValues[i]);
        glVertex3f(centerX - upperW2, innerTopY, zValues[i + 1]);
        glVertex3f(centerX - lowerW2, innerBottomY, zValues[i + 1]);
        glVertex3f(centerX - lowerW1, innerBottomY, zValues[i]);
        glEnd();
    }
}

// =====================================================
// Draw the boat's inner floor as narrow strips along Z.
// =====================================================
static void DrawBoatInnerFloor(
    float centerX,
    const float zValues[],
    const float widths[],
    float floorY)
{
    glColor3f(0.55f, 0.39f, 0.23f);

    for (int i = 0; i < CASHIER_STATION_COUNT - 1; ++i)
    {
        float w1 = widths[i] * 0.60f;
        float w2 = widths[i + 1] * 0.60f;

        glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);

        // Right half of the inner floor.
        glVertex3f(centerX, floorY, zValues[i]);
        glVertex3f(centerX + w1, floorY, zValues[i]);
        glVertex3f(centerX + w2, floorY, zValues[i + 1]);
        glVertex3f(centerX, floorY, zValues[i + 1]);
        glEnd();

        glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);

        // Left half of the inner floor.
        glVertex3f(centerX - w1, floorY, zValues[i]);
        glVertex3f(centerX, floorY, zValues[i]);
        glVertex3f(centerX, floorY, zValues[i + 1]);
        glVertex3f(centerX - w2, floorY, zValues[i + 1]);
        glEnd();
    }
}

// =====================================================
// Draw the continuous white gunwale/rim along both sides.
// =====================================================
static void DrawBoatGunwales(
    float centerX,
    const float zValues[],
    const float widths[],
    float railY,
    float railThickness)
{
    glColor3f(0.94f, 0.95f, 0.91f);

    for (int i = 0; i < CASHIER_STATION_COUNT - 1; ++i)
    {
        float outer1 = widths[i] + 0.08f;
        float outer2 = widths[i + 1] + 0.08f;
        float inner1 = ClampPositive(widths[i] - 0.20f);
        float inner2 = ClampPositive(widths[i + 1] - 0.20f);

        // Right gunwale top.
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(centerX + inner1, railY, zValues[i]);
        glVertex3f(centerX + outer1, railY, zValues[i]);
        glVertex3f(centerX + outer2, railY, zValues[i + 1]);
        glVertex3f(centerX + inner2, railY, zValues[i + 1]);
        glEnd();

        // Left gunwale top.
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(centerX - outer1, railY, zValues[i]);
        glVertex3f(centerX - inner1, railY, zValues[i]);
        glVertex3f(centerX - inner2, railY, zValues[i + 1]);
        glVertex3f(centerX - outer2, railY, zValues[i + 1]);
        glEnd();

        // Outer vertical edge of the right gunwale.
        glBegin(GL_QUADS);
        glNormal3f(1.0f, 0.0f, 0.0f);
        glVertex3f(centerX + outer1, railY - railThickness, zValues[i]);
        glVertex3f(centerX + outer2, railY - railThickness, zValues[i + 1]);
        glVertex3f(centerX + outer2, railY, zValues[i + 1]);
        glVertex3f(centerX + outer1, railY, zValues[i]);
        glEnd();

        // Outer vertical edge of the left gunwale.
        glBegin(GL_QUADS);
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glVertex3f(centerX - outer1, railY, zValues[i]);
        glVertex3f(centerX - outer2, railY, zValues[i + 1]);
        glVertex3f(centerX - outer2, railY - railThickness, zValues[i + 1]);
        glVertex3f(centerX - outer1, railY - railThickness, zValues[i]);
        glEnd();
    }
}

// =====================================================
// Close the flat stern and the narrow pointed bow.
// =====================================================
static void DrawBoatEnds(
    float centerX,
    const float zValues[],
    const float widths[],
    float bottomY,
    float waterlineY,
    float topY)
{
    // Stern: broad flat end, at the kitchen/pass-through side (-Z).
    float sternZ = zValues[0];
    float sternBottom = widths[0] * 0.68f;
    float sternMiddle = widths[0] * 0.84f;
    float sternTop = widths[0];

    // Red lower stern.
    glColor3f(0.72f, 0.12f, 0.10f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(centerX - sternBottom, bottomY, sternZ);
    glVertex3f(centerX + sternBottom, bottomY, sternZ);
    glVertex3f(centerX + sternMiddle, waterlineY, sternZ);
    glVertex3f(centerX - sternMiddle, waterlineY, sternZ);
    glEnd();

    // White upper stern.
    glColor3f(0.88f, 0.91f, 0.90f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(centerX - sternMiddle, waterlineY, sternZ);
    glVertex3f(centerX + sternMiddle, waterlineY, sternZ);
    glVertex3f(centerX + sternTop, topY, sternZ);
    glVertex3f(centerX - sternTop, topY, sternZ);
    glEnd();

    // Bow: narrow vertical closing face at the pointed end (+Z).
    float bowZ = zValues[CASHIER_STATION_COUNT - 1];
    float bowBottom = widths[CASHIER_STATION_COUNT - 1] * 0.68f;
    float bowTop = widths[CASHIER_STATION_COUNT - 1];

    glColor3f(0.88f, 0.91f, 0.90f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(centerX - bowBottom, bottomY, bowZ);
    glVertex3f(centerX + bowBottom, bottomY, bowZ);
    glVertex3f(centerX + bowTop, topY, bowZ);
    glVertex3f(centerX - bowTop, topY, bowZ);
    glEnd();
}

// =====================================================
// Draw the rowboat cashier counter.
// It is open at the top, with a red lower hull, white sides,
// a white gunwale and a visible inner well. No texture is used.
// =====================================================
void RestaurantCashier::Draw() const
{
    const float centerX = KrustyKrabLayout::CASHIER_CENTER_X;
    const float sternZ = KrustyKrabLayout::CASHIER_STERN_Z;
    const float bowZ = KrustyKrabLayout::CASHIER_BOW_Z;

    const float bottomY = KrustyKrabLayout::CASHIER_BOTTOM_Y;
    const float waterlineY = KrustyKrabLayout::CASHIER_WATERLINE_Y;
    const float sideTopY = KrustyKrabLayout::CASHIER_SIDE_TOP_Y;
    const float railY = KrustyKrabLayout::CASHIER_RAIL_Y;
    const float railThickness = KrustyKrabLayout::CASHIER_RAIL_THICKNESS;
    const float innerFloorY = KrustyKrabLayout::CASHIER_INNER_FLOOR_Y;

    if (bowZ <= sternZ || sideTopY <= bottomY)
        return;

    // Seven stations define the boat outline from stern (-Z) to bow (+Z).
    const float stationT[CASHIER_STATION_COUNT] =
    {
        0.00f, 0.12f, 0.30f, 0.50f, 0.70f, 0.88f, 1.00f
    };

    const float halfWidths[CASHIER_STATION_COUNT] =
    {
        1.15f, 1.32f, 1.35f, 1.22f, 0.92f, 0.48f, 0.045f
    };

    float zValues[CASHIER_STATION_COUNT];
    for (int i = 0; i < CASHIER_STATION_COUNT; ++i)
    {
        zValues[i] = sternZ + (bowZ - sternZ) * stationT[i];
    }

    glPushAttrib(
        GL_ENABLE_BIT |
        GL_CURRENT_BIT |
        GL_TEXTURE_BIT |
        GL_LIGHTING_BIT
    );

    // The boat is drawn with solid cartoon colors only.
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);

    // ---------------------------------------------
    // 1. Red lower hull
    // ---------------------------------------------
    DrawLowerHullSide(
        centerX, zValues, halfWidths, true,
        bottomY, waterlineY
    );

    DrawLowerHullSide(
        centerX, zValues, halfWidths, false,
        bottomY, waterlineY
    );

    // ---------------------------------------------
    // 2. White upper hull sides
    // ---------------------------------------------
    DrawUpperHullSide(
        centerX, zValues, halfWidths, true,
        waterlineY, sideTopY
    );

    DrawUpperHullSide(
        centerX, zValues, halfWidths, false,
        waterlineY, sideTopY
    );

    // ---------------------------------------------
    // 3. Inner cavity and inner floor
    // ---------------------------------------------
    DrawInnerBoatWalls(
        centerX, zValues, halfWidths,
        innerFloorY, sideTopY - 0.10f
    );

    DrawBoatInnerFloor(
        centerX, zValues, halfWidths,
        innerFloorY
    );

    // ---------------------------------------------
    // 4. White top rails/gunwales
    // ---------------------------------------------
    DrawBoatGunwales(
        centerX, zValues, halfWidths,
        railY, railThickness
    );

    // ---------------------------------------------
    // 5. Close the stern and pointed bow
    // ---------------------------------------------
    DrawBoatEnds(
        centerX, zValues, halfWidths,
        bottomY, waterlineY, sideTopY
    );

    glPopAttrib();
}

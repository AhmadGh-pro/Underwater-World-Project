#include <windows.h>
#include <gl.h>
#include <cmath>

#include "RestaurantBackRooms.h"
#include "KrustyKrabLayout.h"
#include "RestaurantDoor.h"
#include "LitSurface.h"

// =====================================================
// Shared local settings for the metal room construction.
// The arched openings use the same profile exponent as
// RestaurantDoor, so the empty portals match the reusable doors.
// =====================================================
static const float BACK_ROOMS_PI = 3.14159265f;
static const float METAL_TEXTURE_SCALE = 0.18f;
static const float ROOM_DOOR_ARCH_POWER = 0.69f;


// =====================================================
// Fill one arched room opening with the textured door.
// =====================================================
static void DrawRoomDoor(
    float centerX,
    float halfWidth,
    float springY,
    float archHeight,
    int doorTexture,
    float doorAngle)
{
    const float edgeColor[3] = { 0.12f, 0.19f, 0.34f };
    const float depth = 0.10f;
    const float centerZ = (KrustyKrabLayout::ROOM_PARTITION_BACK_Z +
                           KrustyKrabLayout::ROOM_PARTITION_FRONT_Z) * 0.5f;

    // Swing into the room around the left edge.
    glPushMatrix();
    glTranslatef(centerX - halfWidth, 0.0f, centerZ);
    glRotatef(doorAngle, 0.0f, 1.0f, 0.0f);
    glTranslatef(-(centerX - halfWidth), 0.0f, -centerZ);

    RestaurantDoor door;
    door.Draw(
        centerX,
        KrustyKrabLayout::FLOOR_Y,
        centerZ,
        halfWidth * 2.0f,
        springY - KrustyKrabLayout::FLOOR_Y,
        archHeight,
        depth,
        RestaurantDoor::FACE_POS_Z,
        doorTexture,
        edgeColor
    );

    glPopMatrix();
}

// =====================================================
// Door between the kitchen and the office. It stands in
// the divider wall, which runs along the Z direction.
// =====================================================
static void DrawKitchenOfficeDoor(int doorTexture, float doorAngle)
{
    const float edgeColor[3] = { 0.12f, 0.19f, 0.34f };

    const float hingeX = KrustyKrabLayout::OFFICE_KITCHEN_WALL_CENTER_X;
    const float hingeZ = KrustyKrabLayout::KITCHEN_OFFICE_DOOR_CENTER_Z -
                         KrustyKrabLayout::KITCHEN_OFFICE_DOOR_HALF_WIDTH;

    // Swing into the office (-X).
    glPushMatrix();
    glTranslatef(hingeX, 0.0f, hingeZ);
    glRotatef(-doorAngle, 0.0f, 1.0f, 0.0f);
    glTranslatef(-hingeX, 0.0f, -hingeZ);

    RestaurantDoor door;
    door.Draw(
        KrustyKrabLayout::OFFICE_KITCHEN_WALL_CENTER_X,
        KrustyKrabLayout::FLOOR_Y,
        KrustyKrabLayout::KITCHEN_OFFICE_DOOR_CENTER_Z,
        KrustyKrabLayout::KITCHEN_OFFICE_DOOR_HALF_WIDTH * 2.0f,
        KrustyKrabLayout::KITCHEN_OFFICE_DOOR_SPRING_Y -
            KrustyKrabLayout::FLOOR_Y,
        KrustyKrabLayout::KITCHEN_OFFICE_DOOR_ARCH_HEIGHT,
        0.10f,
        RestaurantDoor::FACE_POS_X,
        doorTexture,
        edgeColor
    );

    glPopMatrix();
}

// =====================================================
// Bind the shared metal wall texture.
// =====================================================
static void BindMetalWallTexture(int textureID)
{
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, (GLuint)textureID);

    glTexEnvi(
        GL_TEXTURE_ENV,
        GL_TEXTURE_ENV_MODE,
        GL_MODULATE
    );

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glColor3f(1.0f, 1.0f, 1.0f);
}


// =====================================================
// Height of the curved ceiling at a local Z position.
// The rear edge stays fixed while the front dining hall
// extension shifts the centre of the barrel profile +Z.
// =====================================================
static float GetRoomCeilingY(float z)
{
    const float centerZ = KrustyKrabLayout::ROOF_CENTER_Z;
    const float radius = KrustyKrabLayout::ROOF_DEPTH_RADIUS;
    const float springY = KrustyKrabLayout::ROOF_SPRING_Y;
    const float archHeight = KrustyKrabLayout::ROOF_ARCH_HEIGHT;
    const float clearance = KrustyKrabLayout::ROOM_WALL_CEILING_GAP;

    float normalizedZ = (z - centerZ) / radius;
    float value = 1.0f - normalizedZ * normalizedZ;

    if (value < 0.0f)
        value = 0.0f;

    return springY + archHeight * sqrtf(value) - clearance;
}


// =====================================================
// Solid textured metal box.
// Used for wall sections around room doors and the hatch.
// =====================================================
static void DrawTexturedMetalBox(
    float x1, float y1, float z1,
    float x2, float y2, float z2,
    int textureID)
{
    if (textureID < 0 || x2 <= x1 || y2 <= y1 || z2 <= z1)
        return;

    BindMetalWallTexture(textureID);

    // Front face (+Z): dining-hall side, split for lighting.
    const float u1 = x1 * METAL_TEXTURE_SCALE, u2 = x2 * METAL_TEXTURE_SCALE;
    const float v1 = y1 * METAL_TEXTURE_SCALE, v2 = y2 * METAL_TEXTURE_SCALE;
    const float p0[5] = { x1, y1, z2, u1, v1 };
    const float p1[5] = { x2, y1, z2, u2, v1 };
    const float p2[5] = { x2, y2, z2, u2, v2 };
    const float p3[5] = { x1, y2, z2, u1, v2 };

    glNormal3f(0.0f, 0.0f, 1.0f);
    DrawLitSurface(p0, p1, p2, p3,
        (int)((x2 - x1) / 0.35f) + 1, (int)((y2 - y1) / 0.35f) + 1);

    glBegin(GL_QUADS);

    // Back face (-Z): room side.
    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(x2 * METAL_TEXTURE_SCALE, y1 * METAL_TEXTURE_SCALE);
    glVertex3f(x2, y1, z1);
    glTexCoord2f(x1 * METAL_TEXTURE_SCALE, y1 * METAL_TEXTURE_SCALE);
    glVertex3f(x1, y1, z1);
    glTexCoord2f(x1 * METAL_TEXTURE_SCALE, y2 * METAL_TEXTURE_SCALE);
    glVertex3f(x1, y2, z1);
    glTexCoord2f(x2 * METAL_TEXTURE_SCALE, y2 * METAL_TEXTURE_SCALE);
    glVertex3f(x2, y2, z1);

    // Right end (+X).
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(z1 * METAL_TEXTURE_SCALE, y1 * METAL_TEXTURE_SCALE);
    glVertex3f(x2, y1, z1);
    glTexCoord2f(z2 * METAL_TEXTURE_SCALE, y1 * METAL_TEXTURE_SCALE);
    glVertex3f(x2, y1, z2);
    glTexCoord2f(z2 * METAL_TEXTURE_SCALE, y2 * METAL_TEXTURE_SCALE);
    glVertex3f(x2, y2, z2);
    glTexCoord2f(z1 * METAL_TEXTURE_SCALE, y2 * METAL_TEXTURE_SCALE);
    glVertex3f(x2, y2, z1);

    // Left end (-X).
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(z2 * METAL_TEXTURE_SCALE, y1 * METAL_TEXTURE_SCALE);
    glVertex3f(x1, y1, z2);
    glTexCoord2f(z1 * METAL_TEXTURE_SCALE, y1 * METAL_TEXTURE_SCALE);
    glVertex3f(x1, y1, z1);
    glTexCoord2f(z1 * METAL_TEXTURE_SCALE, y2 * METAL_TEXTURE_SCALE);
    glVertex3f(x1, y2, z1);
    glTexCoord2f(z2 * METAL_TEXTURE_SCALE, y2 * METAL_TEXTURE_SCALE);
    glVertex3f(x1, y2, z2);

    // Top face.
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(x1 * METAL_TEXTURE_SCALE, z1 * METAL_TEXTURE_SCALE);
    glVertex3f(x1, y2, z1);
    glTexCoord2f(x1 * METAL_TEXTURE_SCALE, z2 * METAL_TEXTURE_SCALE);
    glVertex3f(x1, y2, z2);
    glTexCoord2f(x2 * METAL_TEXTURE_SCALE, z2 * METAL_TEXTURE_SCALE);
    glVertex3f(x2, y2, z2);
    glTexCoord2f(x2 * METAL_TEXTURE_SCALE, z1 * METAL_TEXTURE_SCALE);
    glVertex3f(x2, y2, z1);

    // Bottom face.
    glNormal3f(0.0f, -1.0f, 0.0f);
    glTexCoord2f(x1 * METAL_TEXTURE_SCALE, z2 * METAL_TEXTURE_SCALE);
    glVertex3f(x1, y1, z2);
    glTexCoord2f(x1 * METAL_TEXTURE_SCALE, z1 * METAL_TEXTURE_SCALE);
    glVertex3f(x1, y1, z1);
    glTexCoord2f(x2 * METAL_TEXTURE_SCALE, z1 * METAL_TEXTURE_SCALE);
    glVertex3f(x2, y1, z1);
    glTexCoord2f(x2 * METAL_TEXTURE_SCALE, z2 * METAL_TEXTURE_SCALE);
    glVertex3f(x2, y1, z2);

    glEnd();
}


// =====================================================
// Full metal room divider running in the Z direction.
// The upper edge follows the barrel roof curve.
// =====================================================
static void DrawTexturedRoomDivider(
    float centerX,
    float thickness,
    float zStart,
    float zEnd,
    float bottomY,
    int textureID)
{
    if (textureID < 0 || zEnd <= zStart)
        return;

    const int segments = 48;
    const float x1 = centerX - thickness * 0.5f;
    const float x2 = centerX + thickness * 0.5f;

    BindMetalWallTexture(textureID);

    for (int i = 0; i < segments; ++i)
    {
        float z1 = zStart + (zEnd - zStart) * (float)i / (float)segments;
        float z2 = zStart + (zEnd - zStart) * (float)(i + 1) / (float)segments;

        float top1 = GetRoomCeilingY(z1);
        float top2 = GetRoomCeilingY(z2);

        float u1 = (z1 - zStart) * METAL_TEXTURE_SCALE;
        float u2 = (z2 - zStart) * METAL_TEXTURE_SCALE;
        float vBottom = bottomY * METAL_TEXTURE_SCALE;
        float vTop1 = top1 * METAL_TEXTURE_SCALE;
        float vTop2 = top2 * METAL_TEXTURE_SCALE;

        glBegin(GL_QUADS);

        // Left face (-X).
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glTexCoord2f(u1, vBottom); glVertex3f(x1, bottomY, z1);
        glTexCoord2f(u2, vBottom); glVertex3f(x1, bottomY, z2);
        glTexCoord2f(u2, vTop2);   glVertex3f(x1, top2, z2);
        glTexCoord2f(u1, vTop1);   glVertex3f(x1, top1, z1);

        // Right face (+X).
        glNormal3f(1.0f, 0.0f, 0.0f);
        glTexCoord2f(u2, vBottom); glVertex3f(x2, bottomY, z2);
        glTexCoord2f(u1, vBottom); glVertex3f(x2, bottomY, z1);
        glTexCoord2f(u1, vTop1);   glVertex3f(x2, top1, z1);
        glTexCoord2f(u2, vTop2);   glVertex3f(x2, top2, z2);

        // Top edge follows the roof.
        glNormal3f(0.0f, 1.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f);       glVertex3f(x1, top1, z1);
        glTexCoord2f(1.0f, 0.0f);       glVertex3f(x2, top1, z1);
        glTexCoord2f(1.0f, u2 - u1);    glVertex3f(x2, top2, z2);
        glTexCoord2f(0.0f, u2 - u1);    glVertex3f(x1, top2, z2);

        glEnd();
    }

    // Rear end cap.
    float topStart = GetRoomCeilingY(zStart);
    float topEnd = GetRoomCeilingY(zEnd);

    glBegin(GL_QUADS);

    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.0f, bottomY * METAL_TEXTURE_SCALE);
    glVertex3f(x1, bottomY, zStart);
    glTexCoord2f(thickness * METAL_TEXTURE_SCALE, bottomY * METAL_TEXTURE_SCALE);
    glVertex3f(x2, bottomY, zStart);
    glTexCoord2f(thickness * METAL_TEXTURE_SCALE, topStart * METAL_TEXTURE_SCALE);
    glVertex3f(x2, topStart, zStart);
    glTexCoord2f(0.0f, topStart * METAL_TEXTURE_SCALE);
    glVertex3f(x1, topStart, zStart);

    // Front end cap.
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, bottomY * METAL_TEXTURE_SCALE);
    glVertex3f(x2, bottomY, zEnd);
    glTexCoord2f(thickness * METAL_TEXTURE_SCALE, bottomY * METAL_TEXTURE_SCALE);
    glVertex3f(x1, bottomY, zEnd);
    glTexCoord2f(thickness * METAL_TEXTURE_SCALE, topEnd * METAL_TEXTURE_SCALE);
    glVertex3f(x1, topEnd, zEnd);
    glTexCoord2f(0.0f, topEnd * METAL_TEXTURE_SCALE);
    glVertex3f(x2, topEnd, zEnd);

    glEnd();
}


// =====================================================
// Arched header above an opening in the dining partition.
// The doorway's lower edge is curved; the wall itself is
// built around that shape rather than patched afterwards.
// =====================================================
static void DrawMetalArchedHeaderInXPlane(
    float centerX,
    float halfWidth,
    float bottomY,
    float springY,
    float archHeight,
    float wallTopY,
    float zBack,
    float zFront,
    int textureID)
{
    if (textureID < 0)
        return;

    const int segments = 32;
    BindMetalWallTexture(textureID);

    for (int i = 0; i < segments; ++i)
    {
        float a1 = BACK_ROOMS_PI - (float)i * BACK_ROOMS_PI / (float)segments;
        float a2 = BACK_ROOMS_PI - (float)(i + 1) * BACK_ROOMS_PI / (float)segments;

        float x1 = centerX + halfWidth * cosf(a1);
        float x2 = centerX + halfWidth * cosf(a2);

        float y1 = springY + archHeight * powf(sinf(a1), ROOM_DOOR_ARCH_POWER);
        float y2 = springY + archHeight * powf(sinf(a2), ROOM_DOOR_ARCH_POWER);

        if (y1 < bottomY) y1 = bottomY;
        if (y2 < bottomY) y2 = bottomY;

        // Dining-hall face (+Z), split vertically for lighting.
        const float u1 = x1 * METAL_TEXTURE_SCALE;
        const float u2 = x2 * METAL_TEXTURE_SCALE;
        const float p0[5] = { x1, y1, zFront, u1, y1 * METAL_TEXTURE_SCALE };
        const float p1[5] = { x2, y2, zFront, u2, y2 * METAL_TEXTURE_SCALE };
        const float p2[5] = { x2, wallTopY, zFront, u2, wallTopY * METAL_TEXTURE_SCALE };
        const float p3[5] = { x1, wallTopY, zFront, u1, wallTopY * METAL_TEXTURE_SCALE };

        glNormal3f(0.0f, 0.0f, 1.0f);
        DrawLitSurface(p0, p1, p2, p3, 1, 10);

        glBegin(GL_QUADS);

        // Room face (-Z).
        glNormal3f(0.0f, 0.0f, -1.0f);
        glTexCoord2f(x1 * METAL_TEXTURE_SCALE, wallTopY * METAL_TEXTURE_SCALE);
        glVertex3f(x1, wallTopY, zBack);
        glTexCoord2f(x2 * METAL_TEXTURE_SCALE, wallTopY * METAL_TEXTURE_SCALE);
        glVertex3f(x2, wallTopY, zBack);
        glTexCoord2f(x2 * METAL_TEXTURE_SCALE, y2 * METAL_TEXTURE_SCALE);
        glVertex3f(x2, y2, zBack);
        glTexCoord2f(x1 * METAL_TEXTURE_SCALE, y1 * METAL_TEXTURE_SCALE);
        glVertex3f(x1, y1, zBack);

        // Underside of the curved header, closing wall thickness.
        glNormal3f(0.0f, -1.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x1, y1, zBack);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x2, y2, zBack);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(x2, y2, zFront);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(x1, y1, zFront);

        // Top of the strip, joining the roof-height wall above it.
        glNormal3f(0.0f, 1.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x1, wallTopY, zBack);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(x1, wallTopY, zFront);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(x2, wallTopY, zFront);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x2, wallTopY, zBack);

        glEnd();
    }
}


// =====================================================
// Arched opening cut into a wall that runs in the Z direction.
// Used for the additional passage between the kitchen and office.
// =====================================================
static void DrawTexturedRoomDividerWithArchedDoor(
    float centerX,
    float thickness,
    float zStart,
    float zEnd,
    float bottomY,
    float doorCenterZ,
    float doorHalfWidth,
    float springY,
    float archHeight,
    int textureID)
{
    const float doorStart = doorCenterZ - doorHalfWidth;
    const float doorEnd = doorCenterZ + doorHalfWidth;

    // Solid wall portions before and after the opening.
    DrawTexturedRoomDivider(
        centerX, thickness, zStart, doorStart, bottomY, textureID
    );

    DrawTexturedRoomDivider(
        centerX, thickness, doorEnd, zEnd, bottomY, textureID
    );

    const int segments = 32;
    const float x1 = centerX - thickness * 0.5f;
    const float x2 = centerX + thickness * 0.5f;

    BindMetalWallTexture(textureID);

    for (int i = 0; i < segments; ++i)
    {
        float a1 = (float)i * BACK_ROOMS_PI / (float)segments;
        float a2 = (float)(i + 1) * BACK_ROOMS_PI / (float)segments;

        float z1 = doorCenterZ - doorHalfWidth * cosf(a1);
        float z2 = doorCenterZ - doorHalfWidth * cosf(a2);

        float y1 = springY + archHeight * powf(sinf(a1), ROOM_DOOR_ARCH_POWER);
        float y2 = springY + archHeight * powf(sinf(a2), ROOM_DOOR_ARCH_POWER);
        float top1 = GetRoomCeilingY(z1);
        float top2 = GetRoomCeilingY(z2);

        glBegin(GL_QUADS);

        // Left face (-X).
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glTexCoord2f(z1 * METAL_TEXTURE_SCALE, y1 * METAL_TEXTURE_SCALE);
        glVertex3f(x1, y1, z1);
        glTexCoord2f(z2 * METAL_TEXTURE_SCALE, y2 * METAL_TEXTURE_SCALE);
        glVertex3f(x1, y2, z2);
        glTexCoord2f(z2 * METAL_TEXTURE_SCALE, top2 * METAL_TEXTURE_SCALE);
        glVertex3f(x1, top2, z2);
        glTexCoord2f(z1 * METAL_TEXTURE_SCALE, top1 * METAL_TEXTURE_SCALE);
        glVertex3f(x1, top1, z1);

        // Right face (+X).
        glNormal3f(1.0f, 0.0f, 0.0f);
        glTexCoord2f(z2 * METAL_TEXTURE_SCALE, y2 * METAL_TEXTURE_SCALE);
        glVertex3f(x2, y2, z2);
        glTexCoord2f(z1 * METAL_TEXTURE_SCALE, y1 * METAL_TEXTURE_SCALE);
        glVertex3f(x2, y1, z1);
        glTexCoord2f(z1 * METAL_TEXTURE_SCALE, top1 * METAL_TEXTURE_SCALE);
        glVertex3f(x2, top1, z1);
        glTexCoord2f(z2 * METAL_TEXTURE_SCALE, top2 * METAL_TEXTURE_SCALE);
        glVertex3f(x2, top2, z2);

        // Curved underside of the metal header.
        glNormal3f(0.0f, -1.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x1, y1, z1);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x1, y2, z2);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(x2, y2, z2);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(x2, y1, z1);

        // Top strip joining the curved header to the roof.
        glNormal3f(0.0f, 1.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x1, top1, z1);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(x1, top2, z2);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(x2, top2, z2);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(x2, top1, z1);

        glEnd();
    }
}


// =====================================================
// Main rear-room rendering.
// =====================================================
void RestaurantBackRooms::Draw(
    const RestaurantTextures& textures, const RestaurantDoors& doors)
{
    if (textures.metalWall < 0)
        return;

    glPushAttrib(
        GL_ENABLE_BIT |
        GL_CURRENT_BIT |
        GL_TEXTURE_BIT |
        GL_LIGHTING_BIT
    );

    // The metal walls react to the world lights.
    glEnable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);

    // 1. Room dividers, including the new kitchen-office passage
    //    and the closed street-facing restroom wall.
    DrawRoomDividerWalls(textures.metalWall);

    // 2. Metal partition facing the dining hall.
    //    All three room doorways now have arched tops.
    DrawDiningPartition(textures.metalWall);

    // 3. Serving shelf below the central pass-through hatch.
    DrawFoodPassThroughShelf(textures.metalWall);

    // Closed doors in the three dining-hall openings.
    DrawRoomDoor(
        KrustyKrabLayout::OFFICE_DOOR_CENTER_X,
        KrustyKrabLayout::OFFICE_DOOR_HALF_WIDTH,
        KrustyKrabLayout::OFFICE_DOOR_SPRING_Y,
        KrustyKrabLayout::OFFICE_DOOR_ARCH_HEIGHT,
        textures.door, doors.Angle(RestaurantDoors::OFFICE));
    DrawRoomDoor(
        KrustyKrabLayout::KITCHEN_ROOM_DOOR_CENTER_X,
        KrustyKrabLayout::KITCHEN_ROOM_DOOR_HALF_WIDTH,
        KrustyKrabLayout::KITCHEN_ROOM_DOOR_SPRING_Y,
        KrustyKrabLayout::KITCHEN_ROOM_DOOR_ARCH_HEIGHT,
        textures.door, doors.Angle(RestaurantDoors::KITCHEN));
    DrawRoomDoor(
        KrustyKrabLayout::RESTROOM_DOOR_CENTER_X,
        KrustyKrabLayout::RESTROOM_DOOR_HALF_WIDTH,
        KrustyKrabLayout::RESTROOM_DOOR_SPRING_Y,
        KrustyKrabLayout::RESTROOM_DOOR_ARCH_HEIGHT,
        textures.door, doors.Angle(RestaurantDoors::RESTROOM));

    // Inner door between the kitchen and the office.
    DrawKitchenOfficeDoor(textures.door,
        doors.Angle(RestaurantDoors::KITCHEN_OFFICE));

    glPopAttrib();
}


// =====================================================
// Internal room dividers:
// - arched passage between office and kitchen
// - solid divider between kitchen and restroom
// - solid exterior metal wall on +X, closing the restroom
//   street side while leaving the dining-hall side glazed.
// =====================================================
void RestaurantBackRooms::DrawRoomDividerWalls(int metalTexture)
{
    const float zStart = KrustyKrabLayout::ROOM_BACK_INNER_Z;
    const float zEnd = KrustyKrabLayout::ROOM_PARTITION_BACK_Z;
    const float bottomY = KrustyKrabLayout::FLOOR_Y;
    const float thickness = KrustyKrabLayout::ROOM_INTERNAL_WALL_THICKNESS;

    // Office / kitchen divider with an additional arched doorway.
    DrawTexturedRoomDividerWithArchedDoor(
        KrustyKrabLayout::OFFICE_KITCHEN_WALL_CENTER_X,
        thickness,
        zStart,
        zEnd,
        bottomY,
        KrustyKrabLayout::KITCHEN_OFFICE_DOOR_CENTER_Z,
        KrustyKrabLayout::KITCHEN_OFFICE_DOOR_HALF_WIDTH,
        KrustyKrabLayout::KITCHEN_OFFICE_DOOR_SPRING_Y,
        KrustyKrabLayout::KITCHEN_OFFICE_DOOR_ARCH_HEIGHT,
        metalTexture
    );

    // Kitchen / restroom divider remains fully closed.
    DrawTexturedRoomDivider(
        KrustyKrabLayout::KITCHEN_RESTROOM_WALL_CENTER_X,
        thickness,
        zStart,
        zEnd,
        bottomY,
        metalTexture
    );

    // Street-facing (+X) restroom pane replacement.
    // Draw ONLY the former rectangular glass area as metal:
    //   - Y: from the top of the wooden foundation to the normal glass top.
    //   - X: from the inner side boundary to the inner face of the wooden arch.
    //   - Z: exactly the restroom length, ending flush with the dining divider.
    // The curved wooden side section above and the wooden base beam below
    // are deliberately NOT covered by this metal panel.
    DrawTexturedMetalBox(
        KrustyKrabLayout::RESTROOM_EXTERIOR_WALL_INNER_X,
        KrustyKrabLayout::RESTROOM_EXTERIOR_WALL_BOTTOM_Y,
        KrustyKrabLayout::RESTROOM_EXTERIOR_WALL_BACK_Z,
        KrustyKrabLayout::RESTROOM_EXTERIOR_WALL_OUTER_X,
        KrustyKrabLayout::RESTROOM_EXTERIOR_WALL_TOP_Y,
        KrustyKrabLayout::RESTROOM_EXTERIOR_WALL_FRONT_Z,
        metalTexture
    );
}


// =====================================================
// Dining partition with:
// - arched office doorway on the left
// - centered food pass-through opposite the main entrance
// - arched kitchen doorway to the right of the hatch
// - arched restroom doorway on the far right
// =====================================================
void RestaurantBackRooms::DrawDiningPartition(int metalTexture)
{
    const float left = KrustyKrabLayout::ROOM_LEFT_X;
    const float right = KrustyKrabLayout::ROOM_RIGHT_X;
    const float zBack = KrustyKrabLayout::ROOM_PARTITION_BACK_Z;
    const float zFront = KrustyKrabLayout::ROOM_PARTITION_FRONT_Z;
    const float bottom = KrustyKrabLayout::FLOOR_Y;
    const float top = GetRoomCeilingY((zBack + zFront) * 0.5f);

    // Door opening limits in X.
    const float officeLeft = KrustyKrabLayout::OFFICE_DOOR_CENTER_X -
        KrustyKrabLayout::OFFICE_DOOR_HALF_WIDTH;
    const float officeRight = KrustyKrabLayout::OFFICE_DOOR_CENTER_X +
        KrustyKrabLayout::OFFICE_DOOR_HALF_WIDTH;

    const float hatchLeft = KrustyKrabLayout::KITCHEN_HATCH_CENTER_X -
        KrustyKrabLayout::KITCHEN_HATCH_HALF_WIDTH;
    const float hatchRight = KrustyKrabLayout::KITCHEN_HATCH_CENTER_X +
        KrustyKrabLayout::KITCHEN_HATCH_HALF_WIDTH;

    const float kitchenLeft = KrustyKrabLayout::KITCHEN_ROOM_DOOR_CENTER_X -
        KrustyKrabLayout::KITCHEN_ROOM_DOOR_HALF_WIDTH;
    const float kitchenRight = KrustyKrabLayout::KITCHEN_ROOM_DOOR_CENTER_X +
        KrustyKrabLayout::KITCHEN_ROOM_DOOR_HALF_WIDTH;

    const float restroomLeft = KrustyKrabLayout::RESTROOM_DOOR_CENTER_X -
        KrustyKrabLayout::RESTROOM_DOOR_HALF_WIDTH;
    const float restroomRight = KrustyKrabLayout::RESTROOM_DOOR_CENTER_X +
        KrustyKrabLayout::RESTROOM_DOOR_HALF_WIDTH;

    // -------------------------------------------------
    // Left of the office doorway.
    // -------------------------------------------------
    DrawTexturedMetalBox(left, bottom, zBack, officeLeft, top, zFront, metalTexture);

    // Arched office doorway header.
    DrawMetalArchedHeaderInXPlane(
        KrustyKrabLayout::OFFICE_DOOR_CENTER_X,
        KrustyKrabLayout::OFFICE_DOOR_HALF_WIDTH,
        KrustyKrabLayout::OFFICE_DOOR_BOTTOM_Y,
        KrustyKrabLayout::OFFICE_DOOR_SPRING_Y,
        KrustyKrabLayout::OFFICE_DOOR_ARCH_HEIGHT,
        top, zBack, zFront, metalTexture
    );

    // -------------------------------------------------
    // Solid wall between office doorway and service hatch.
    // -------------------------------------------------
    DrawTexturedMetalBox(officeRight, bottom, zBack, hatchLeft, top, zFront, metalTexture);

    // -------------------------------------------------
    // Centered rectangular food pass-through hatch.
    // -------------------------------------------------
    DrawTexturedMetalBox(
        hatchLeft, bottom, zBack,
        hatchRight, KrustyKrabLayout::KITCHEN_HATCH_BOTTOM_Y, zFront,
        metalTexture
    );

    DrawTexturedMetalBox(
        hatchLeft, KrustyKrabLayout::KITCHEN_HATCH_TOP_Y, zBack,
        hatchRight, top, zFront,
        metalTexture
    );

    // -------------------------------------------------
    // Solid wall between hatch and shifted kitchen doorway.
    // -------------------------------------------------
    DrawTexturedMetalBox(hatchRight, bottom, zBack, kitchenLeft, top, zFront, metalTexture);

    // Arched kitchen doorway, shifted to the right within the kitchen.
    DrawMetalArchedHeaderInXPlane(
        KrustyKrabLayout::KITCHEN_ROOM_DOOR_CENTER_X,
        KrustyKrabLayout::KITCHEN_ROOM_DOOR_HALF_WIDTH,
        KrustyKrabLayout::KITCHEN_ROOM_DOOR_BOTTOM_Y,
        KrustyKrabLayout::KITCHEN_ROOM_DOOR_SPRING_Y,
        KrustyKrabLayout::KITCHEN_ROOM_DOOR_ARCH_HEIGHT,
        top, zBack, zFront, metalTexture
    );

    // -------------------------------------------------
    // Solid wall between kitchen and restroom doorways.
    // -------------------------------------------------
    DrawTexturedMetalBox(kitchenRight, bottom, zBack, restroomLeft, top, zFront, metalTexture);

    // Arched restroom doorway.
    DrawMetalArchedHeaderInXPlane(
        KrustyKrabLayout::RESTROOM_DOOR_CENTER_X,
        KrustyKrabLayout::RESTROOM_DOOR_HALF_WIDTH,
        KrustyKrabLayout::RESTROOM_DOOR_BOTTOM_Y,
        KrustyKrabLayout::RESTROOM_DOOR_SPRING_Y,
        KrustyKrabLayout::RESTROOM_DOOR_ARCH_HEIGHT,
        top, zBack, zFront, metalTexture
    );

    // Remaining wall at the +X end.
    DrawTexturedMetalBox(restroomRight, bottom, zBack, right, top, zFront, metalTexture);
}


// =====================================================
// Food serving shelf. It is now centered at X=0, directly
// opposite the main entrance and the future cashier station.
// =====================================================
void RestaurantBackRooms::DrawFoodPassThroughShelf(int metalTexture)
{
    const float centerX = KrustyKrabLayout::KITCHEN_HATCH_CENTER_X;
    const float halfWidth = KrustyKrabLayout::KITCHEN_HATCH_HALF_WIDTH;
    const float hatchBottom = KrustyKrabLayout::KITCHEN_HATCH_BOTTOM_Y;
    const float shelfThickness = KrustyKrabLayout::KITCHEN_HATCH_SHELF_THICKNESS;

    const float zBack = KrustyKrabLayout::ROOM_PARTITION_BACK_Z;
    const float zFront = KrustyKrabLayout::ROOM_PARTITION_FRONT_Z +
        KrustyKrabLayout::KITCHEN_HATCH_SHELF_PROJECTION;

    DrawTexturedMetalBox(
        centerX - halfWidth,
        hatchBottom - shelfThickness,
        zBack,
        centerX + halfWidth,
        hatchBottom,
        zFront,
        metalTexture
    );
}

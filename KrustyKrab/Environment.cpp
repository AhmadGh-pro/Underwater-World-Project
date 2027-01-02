#include <windows.h>
#include <gl.h>
#include <glu.h>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include "Restaurant/LitSurface.h"
#include "Environment.h"
#include "texture.h"


Environment::Environment()
{
    sandTexture = -1;
	asphaltTexture = -1;
    bubbleQuadric = NULL;
}
Environment::~Environment()
{
    if (bubbleQuadric != NULL)
    {
        gluDeleteQuadric(bubbleQuadric);
        bubbleQuadric = NULL;
    }
}


// تحميل خامة البيئة
bool Environment::Initialize()
{
    char sandPath[] = "Textures\\Seabed\\sand.bmp";

    sandTexture = LoadTexture(sandPath, 255);

    if (sandTexture == -1)
        return false;
	char asphaltPath[] = "Textures\\Seabed\\asphalt.bmp";

	asphaltTexture = LoadTexture(asphaltPath, 255);

	if (asphaltTexture == -1)
		return false;

    // Create bubble drawing object
    if (bubbleQuadric == NULL)
    {
        bubbleQuadric = gluNewQuadric();

        if (bubbleQuadric == NULL)
            return false;

        gluQuadricNormals(bubbleQuadric, GLU_SMOOTH);
        gluQuadricDrawStyle(bubbleQuadric, GLU_FILL);
    }
	// Load Krusty Krab sign model
	char signPath[] =
		"models\\KrustyKrabSign_3DS_Package\\KrustyKrabSign.3ds";

	signModel.Load(signPath);

	// Sign appearance
	signModel.scale = 1.0f;
	signModel.lit = true;

	// Position: left side of the short road
	signModel.pos.x = -5.0f;
	signModel.pos.y = 0.0f;
	signModel.pos.z = 27.0f;

	// The file is Y-up but the loader expects Z-up: stand the model up
	signModel.rot.x = 90.0f;

	// Turn it 180 degrees around the vertical axis
	// (rot.z is the vertical axis after the line above)
	signModel.rot.z = 0.0f;

    // Initialize random generator only once
    static bool randomInitialized = false;

    if (!randomInitialized)
    {
        srand((unsigned int)time(NULL));
        randomInitialized = true;
    }

    InitializeBubbles();
	InitializeFlowers();

    return true;
}
// حساب ارتفاع قاع البحر
float Environment::GetSeabedHeight(float x, float z) const
{
    // Large flat urban area
    const float minX = -75.0f;
    const float maxX =  75.0f;

    const float minZ = -65.0f;
    const float maxZ =  80.0f;

    float dx = 0.0f;
    float dz = 0.0f;

    if (x < minX)
        dx = minX - x;
    else if (x > maxX)
        dx = x - maxX;

    if (z < minZ)
        dz = minZ - z;
    else if (z > maxZ)
        dz = z - maxZ;

    // Completely flat inside the urban area
    if (dx == 0.0f && dz == 0.0f)
        return 0.0f;

    // Gradual transition toward distant hills
    float distance = sqrtf(dx * dx + dz * dz);

    float t = distance / 22.0f;

    if (t > 1.0f)
        t = 1.0f;

    float smooth = t * t * (3.0f - 2.0f * t);

    float hills =
        1.2f * sinf(x * 0.25f) * cosf(z * 0.22f);

    return hills * smooth;
}
///رسم القاع
// Draw seabed
void Environment::DrawSeabed()
{
    glEnable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);

    glBindTexture(GL_TEXTURE_2D, sandTexture);
    glColor3f(1.0f, 1.0f, 1.0f);

    const int columns = 100;
    const int rows = 100;

    const float minX = -100.0f;
    const float maxX = 100.0f;

    const float minZ = -90.0f;
    const float maxZ = 110.0f;

    glBegin(GL_QUADS);

    for (int row = 0; row < rows; row++)
    {
        float z1 = maxZ - (maxZ - minZ) * row / rows;
        float z2 = maxZ - (maxZ - minZ) * (row + 1) / rows;

        float v1 = (maxZ - z1) / 10.0f;
        float v2 = (maxZ - z2) / 10.0f;

        for (int col = 0; col < columns; col++)
        {
            float x1 = minX + (maxX - minX) * col / columns;
            float x2 = minX + (maxX - minX) * (col + 1) / columns;

            float u1 = (x1 - minX) / 8.0f;
            float u2 = (x2 - minX) / 8.0f;

            float y11 = GetSeabedHeight(x1, z1);
            float y21 = GetSeabedHeight(x2, z1);
            float y22 = GetSeabedHeight(x2, z2);
            float y12 = GetSeabedHeight(x1, z2);

            const float cx[4] = { x1, x2, x2, x1 };
            const float cz[4] = { z1, z1, z2, z2 };
            const float cy[4] = { y11, y21, y22, y12 };
            const float cu[4] = { u1, u2, u2, u1 };
            const float cv[4] = { v1, v1, v2, v2 };

            for (int k = 0; k < 4; k++)
            {
                // Normal from the slope of the sand around the vertex.
                glNormal3f(
                    GetSeabedHeight(cx[k] - 0.5f, cz[k]) -
                        GetSeabedHeight(cx[k] + 0.5f, cz[k]),
                    1.0f,
                    GetSeabedHeight(cx[k], cz[k] - 0.5f) -
                        GetSeabedHeight(cx[k], cz[k] + 0.5f));
                glTexCoord2f(cu[k], cv[k]);
                glVertex3f(cx[k], cy[k], cz[k]);
            }
        }
    }

    glEnd();

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
}
// Circular concrete plaza around Krusty Krab
void Environment::DrawConcretePlaza()
{
    const int segments = 120;

    const float radius = 17.0f;
    const float centerX = 0.0f;
    const float centerZ = 7.0f;
    const float groundY = 0.035f;

    // Texture repetition scale
    const float tileSize = 20.0f;

    glPushAttrib(
        GL_ENABLE_BIT |
        GL_CURRENT_BIT |
        GL_POLYGON_BIT |
        GL_TEXTURE_BIT
    );

    glEnable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);

    glBindTexture(GL_TEXTURE_2D, asphaltTexture);

    glColor3f(1.0f, 1.0f, 1.0f);

    // Rings instead of one fan, so lamps can light the plaza.
    const int rings = 24;

    glNormal3f(0.0f, 1.0f, 0.0f);

    for (int ring = 0; ring < rings; ring++)
    {
        const float inner = radius * ring / rings;
        const float outer = radius * (ring + 1) / rings;

        glBegin(GL_QUAD_STRIP);

        for (int i = 0; i <= segments; i++)
        {
            float angle = 2.0f * 3.14159265f * i / segments;
            float c = cosf(angle);
            float s = -sinf(angle);

            glTexCoord2f((centerX + inner * c) / tileSize,
                         (centerZ + inner * s) / tileSize);
            glVertex3f(centerX + inner * c, groundY, centerZ + inner * s);

            glTexCoord2f((centerX + outer * c) / tileSize,
                         (centerZ + outer * s) / tileSize);
            glVertex3f(centerX + outer * c, groundY, centerZ + outer * s);
        }

        glEnd();
    }

    glPopAttrib();
}
void Environment::ResetBubble(int index)
{
    Bubble& b = bubbles[index];

    float randomX = (float)rand() / RAND_MAX;
    float randomZ = (float)rand() / RAND_MAX;
    float randomSize = (float)rand() / RAND_MAX;
    float randomSpeed = (float)rand() / RAND_MAX;
    float randomAlpha = (float)rand() / RAND_MAX;

    // Random position over the seabed
    b.x = -90.0f + randomX * 180.0f;
    b.z = -85.0f + randomZ * 190.0f;

    // Different bubble sizes
    b.radius = 0.15f + randomSize * 0.30f;

    // Different rising speeds
    b.speed = 0.7f + randomSpeed * 1.3f;

    // Transparency
    b.alpha = 0.15f + randomAlpha * 0.20f;

    // Start just above the seabed
    b.y = GetSeabedHeight(b.x, b.z)
        + b.radius + 0.4f;
}


void Environment::InitializeBubbles()
{
    for (int i = 0; i < 30; i++)
    {
        ResetBubble(i);

        // Distribute bubbles at different heights initially
        float randomHeight = (float)rand() / RAND_MAX;

        bubbles[i].y += randomHeight * 20.0f;
    }
}
void Environment::Update(float deltaTime)
{
    for (int i = 0; i < 30; i++)
    {
        Bubble& b = bubbles[i];

        // Move upward
        b.y += b.speed * deltaTime;

        // Slight horizontal movement
        b.x += sinf(b.y * 0.7f + i) * 0.15f
             * deltaTime;

        // Reset after reaching the upper limit
        if (b.y > 28.0f)
        {
            ResetBubble(i);
        }
    }
}
void Environment::DrawBubbles()
{
    if (bubbleQuadric == NULL)
        return;

    glPushAttrib(
        GL_ENABLE_BIT |
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT |
        GL_CURRENT_BIT
    );

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glDepthMask(GL_FALSE);

    for (int i = 0; i < 30; i++)
    {
        Bubble& b = bubbles[i];

        glPushMatrix();

        glTranslatef(b.x, b.y, b.z);

        // Transparent bubble body
        glColor4f(0.55f, 0.88f, 1.0f, b.alpha);

        gluSphere(
            bubbleQuadric,
            b.radius,
            16,
            12
        );

        // Small white highlight
        glPushMatrix();

        glTranslatef(
            -b.radius * 0.28f,
             b.radius * 0.30f,
             b.radius * 0.82f
        );

        glColor4f(1.0f, 1.0f, 1.0f, b.alpha * 2.5f);

        gluSphere(
            bubbleQuadric,
            b.radius * 0.13f,
            8,
            6
        );

        glPopMatrix();

        glPopMatrix();
    }

    glPopAttrib();
}
void Environment::DrawRayShell(
    const SunRay& ray,
    float topWidth,
    float bottomWidth,
    float alpha)
{
    float length = sqrtf(
        ray.slantX * ray.slantX +
        ray.slantZ * ray.slantZ
    );

    if (length < 0.001f)
        length = 1.0f;

    float sideX = -ray.slantZ / length;
    float sideZ = ray.slantX / length;

    float topY = 32.0f;
    float bottomY =
        GetSeabedHeight(ray.x, ray.z) + 0.18f;

    const int steps = 12;

    glBegin(GL_QUAD_STRIP);

    for (int i = 0; i <= steps; i++)
    {
        float t = -1.0f + 2.0f * i / steps;

        float fade = 1.0f - fabsf(t);
        fade = fade * fade;

        float a = alpha * fade * ray.strength;

        float tx = ray.x + ray.slantX
                 + sideX * t * topWidth;

        float tz = ray.z + ray.slantZ
                 + sideZ * t * topWidth;

        float bx = ray.x
                 + sideX * t * bottomWidth;

        float bz = ray.z
                 + sideZ * t * bottomWidth;

        glColor4f(0.80f, 0.96f, 1.0f, a * 0.65f);
        glVertex3f(tx, topY, tz);

        glColor4f(0.90f, 0.98f, 1.0f, a);
        glVertex3f(bx, bottomY, bz);
    }

    glEnd();
}
void Environment::DrawSunPatch(const SunRay& ray)
{
    const int segments = 32;

    float rotation =
        ray.rotation * 3.14159265f / 180.0f;

    float ca = cosf(rotation);
    float sa = sinf(rotation);

    for (int ring = 0; ring < 3; ring++)
    {
        float inner = ring / 3.0f;
        float outer = (ring + 1) / 3.0f;

        float alphaInner =
            0.32f * ray.strength * (1.0f - inner);

        float alphaOuter =
            0.32f * ray.strength * (1.0f - outer);

        glBegin(GL_QUAD_STRIP);

        for (int i = 0; i <= segments; i++)
        {
            float angle =
                2.0f * 3.14159265f * i / segments;

            for (int j = 0; j < 2; j++)
            {
                float t = (j == 0) ? inner : outer;

                float lx =
                    cosf(angle) * ray.patchRadiusX * t;

                float lz =
                    sinf(angle) * ray.patchRadiusZ * t;

                float px = ray.x + lx * ca - lz * sa;
                float pz = ray.z + lx * sa + lz * ca;

                float py =
                    GetSeabedHeight(px, pz) + 0.06f;

                float alpha =
                    (j == 0) ? alphaInner : alphaOuter;

                glColor4f(0.68f, 0.90f, 1.0f, alpha);

                glVertex3f(px, py, pz);
            }
        }

        glEnd();
    }
}
void Environment::DrawSunRays(bool nightMode)
{
    if (nightMode)
        return;

    static const SunRay sunRays[30] =
    {
        {-82,-78, -1.0f, 0.5f, 2.0f, 0.8f, 3.5f, 2.5f, 0.9f, 20},
        {-48,-82,  0.5f, 1.0f, 1.7f, 0.7f, 3.0f, 2.0f, 0.8f, 45},
        {-12,-75, -0.7f, 0.3f, 2.2f, 0.9f, 3.8f, 2.5f, 1.0f, 10},
        { 30,-80,  1.0f, 0.8f, 1.8f, 0.7f, 3.2f, 2.2f, 0.9f, 70},
        { 70,-75, -0.5f, 0.4f, 2.1f, 0.8f, 3.5f, 2.4f, 0.9f, 30},

        {-92,-48,  0.8f, 0.5f, 1.8f, 0.7f, 3.0f, 2.0f, 0.8f, 15},
        {-60,-52, -0.8f, 0.6f, 2.0f, 0.8f, 3.4f, 2.5f, 0.9f, 55},
        {-28,-45,  0.5f, 0.9f, 1.7f, 0.7f, 3.0f, 2.2f, 0.8f, 35},
        { 20,-52, -0.6f, 0.4f, 2.2f, 0.9f, 3.8f, 2.6f, 1.0f, 80},
        { 55,-43,  0.9f, 0.7f, 1.9f, 0.8f, 3.3f, 2.3f, 0.9f, 25},
        { 88,-48, -0.5f, 0.8f, 1.8f, 0.7f, 3.0f, 2.0f, 0.8f, 60},

        {-80,-12,  0.7f, 0.5f, 2.0f, 0.8f, 3.5f, 2.3f, 0.9f, 30},
        {-48,-20, -0.9f, 0.4f, 1.8f, 0.7f, 3.1f, 2.2f, 0.8f, 65},
        { 30,-18,  0.6f, 0.9f, 2.1f, 0.8f, 3.6f, 2.5f, 0.9f, 15},
        { 72,-12, -0.7f, 0.5f, 1.9f, 0.7f, 3.2f, 2.1f, 0.8f, 45},

        {-90, 28,  0.8f, 0.6f, 2.0f, 0.8f, 3.4f, 2.4f, 0.9f, 20},
        {-55, 38, -0.5f, 0.8f, 1.8f, 0.7f, 3.0f, 2.1f, 0.8f, 50},
        { 48, 35,  0.9f, 0.5f, 2.2f, 0.9f, 3.8f, 2.6f, 1.0f, 75},
        { 85, 25, -0.8f, 0.7f, 1.9f, 0.7f, 3.2f, 2.2f, 0.9f, 35},

        {-82, 65,  0.5f, 0.8f, 2.0f, 0.8f, 3.4f, 2.4f, 0.9f, 15},
        {-45, 58, -0.7f, 0.4f, 1.8f, 0.7f, 3.0f, 2.1f, 0.8f, 55},
        { -8, 65,  0.9f, 0.6f, 2.1f, 0.8f, 3.6f, 2.5f, 0.9f, 25},
        { 42, 62, -0.5f, 0.9f, 1.9f, 0.7f, 3.2f, 2.2f, 0.8f, 70},
        { 78, 70,  0.7f, 0.5f, 2.2f, 0.9f, 3.7f, 2.5f, 1.0f, 40},

        {-70, 95, -0.8f, 0.6f, 1.8f, 0.7f, 3.1f, 2.1f, 0.8f, 30},
        {-30, 92,  0.6f, 0.8f, 2.0f, 0.8f, 3.5f, 2.4f, 0.9f, 60},
        { 12, 98, -0.7f, 0.5f, 1.9f, 0.7f, 3.2f, 2.2f, 0.8f, 10},
        { 48, 95,  0.9f, 0.7f, 2.1f, 0.8f, 3.6f, 2.5f, 0.9f, 45},
        { 90, 92, -0.5f, 0.8f, 1.8f, 0.7f, 3.0f, 2.1f, 0.8f, 75},
        { -5, 45,  0.7f, 0.4f, 2.0f, 0.8f, 3.5f, 2.4f, 0.9f, 25}
    };

    glPushAttrib(
        GL_ENABLE_BIT |
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT |
        GL_CURRENT_BIT
    );

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);
    glDisable(GL_FOG);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glDepthMask(GL_FALSE);

    // Draw the 30 light beams
    for (int i = 0; i < 30; i++)
    {
        DrawRayShell(
            sunRays[i],
            sunRays[i].bottomRadius * 1.2f,
            sunRays[i].topRadius * 2.1f,
            0.28f
        );
    }

    // Draw their light patches
    for (int i = 0; i < 30; i++)
    {
        DrawSunPatch(sunRays[i]);
    }

    glPopAttrib();
}

///////////////////////////////////////////////////////////////////////////////////////////// رسم العالم ثلاثي الأبعاد//////////////
void Environment::DrawWorld(bool nightMode)
{
    // Static geometry: built once, then replayed every frame.
	static GLuint worldList = 0;

	if (!glIsList(worldList))
	{
		worldList = glGenLists(1);
		glNewList(worldList, GL_COMPILE);
		DrawSeabed();
		DrawConcretePlaza();
		DrawRoads();
		DrawRestaurantSign();
		glEndList();
	}

	glCallList(worldList);

    DrawBubbles();
    DrawSunRays(nightMode);
    DrawFlowers(nightMode);
}

///////////////////////////////////////////////////////////////////////////////////////////////////

// Background interface
void Environment::DrawBackground(bool nightMode)
{
    DrawWaterBackground(nightMode);
}


// Draw underwater color gradient
void Environment::DrawWaterBackground(bool nightMode)
{
    glPushAttrib(GL_ALL_ATTRIB_BITS);

    // Save projection matrix
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();

    glOrtho(0.0, 1.0, 0.0, 1.0, -1.0, 1.0);

    // Save modelview matrix
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_FOG);
    glDisable(GL_DEPTH_TEST);

    glDepthMask(GL_FALSE);

    glBegin(GL_QUAD_STRIP);

    if (!nightMode)
    {
        // Day colors

        glColor3f(0.015f, 0.25f, 0.38f);
        glVertex2f(0.0f, 0.0f);
        glVertex2f(1.0f, 0.0f);

        glColor3f(0.04f, 0.52f, 0.63f);
        glVertex2f(0.0f, 0.45f);
        glVertex2f(1.0f, 0.45f);

        glColor3f(0.22f, 0.80f, 0.80f);
        glVertex2f(0.0f, 1.0f);
        glVertex2f(1.0f, 1.0f);
    }
    else
    {
        // Night colors

        glColor3f(0.002f, 0.015f, 0.045f);
        glVertex2f(0.0f, 0.0f);
        glVertex2f(1.0f, 0.0f);

        glColor3f(0.006f, 0.07f, 0.15f);
        glVertex2f(0.0f, 0.45f);
        glVertex2f(1.0f, 0.45f);

        glColor3f(0.025f, 0.22f, 0.32f);
        glVertex2f(0.0f, 1.0f);
        glVertex2f(1.0f, 1.0f);
    }

    glEnd();

    // Restore matrices
    glPopMatrix();

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);

    glPopAttrib();
}
//الزهور
void Environment::InitializeFlowers()
{
    const float PI = 3.14159265f;

    for (int i = 0; i < 24; i++)
    {
        // Irregular angular distribution
        float angle =
            2.0f * PI * i / 24.0f
            + sinf(i * 2.17f) * 0.22f;

        // Different distances
        float distance = 58.0f + (i * 17 % 33);

        flowers[i].x = cosf(angle) * distance;
        flowers[i].z = 7.0f + sinf(angle) * distance;

        // Different heights
        flowers[i].y = 14.0f + (i * 11 % 20);

        // Different sizes
        flowers[i].size =
            2.8f + (i * 7 % 7) * 0.45f;

        flowers[i].rotation = (i * 37) % 360;

        flowers[i].colorType = i % 3;
    }
}
void Environment::DrawOneFlower(
    const SkyFlower& flower,
    bool nightMode)
{
    const float PI = 3.14159265f;

    glPushMatrix();

    glTranslatef(
        flower.x,
        flower.y,
        flower.z
    );

    // Face the center of the city
    float yaw = atan2f(
        -flower.x,
        7.0f - flower.z
    ) * 180.0f / PI;

    glRotatef(yaw, 0.0f, 1.0f, 0.0f);

    glRotatef(
        flower.rotation,
        0.0f, 0.0f, 1.0f
    );

    // Flower colors: day and night palettes
    if (!nightMode)
    {
        if (flower.colorType == 0)
            glColor3f(0.98f, 0.20f, 0.53f);

        else if (flower.colorType == 1)
            glColor3f(0.58f, 0.27f, 0.85f);

        else
            glColor3f(0.23f, 0.64f, 0.91f);
    }
    else
    {
        if (flower.colorType == 0)
            glColor3f(0.40f, 0.08f, 0.24f);

        else if (flower.colorType == 1)
            glColor3f(0.22f, 0.10f, 0.35f);

        else
            glColor3f(0.08f, 0.25f, 0.40f);
    }

    const int petalCount = 5;
    const int steps = 28;

    float petalCenter = flower.size * 0.32f;
    float petalLength = flower.size * 0.52f;
    float petalWidth = flower.size * 0.38f;

    // Draw five wider oval petals
    for (int p = 0; p < petalCount; p++)
    {
        float angle =
            2.0f * PI * p / petalCount;

        float ux = cosf(angle);
        float uy = sinf(angle);

        float tx = -uy;
        float ty = ux;

        float cx = ux * petalCenter;
        float cy = uy * petalCenter;

        glBegin(GL_TRIANGLE_FAN);

        glVertex3f(cx, cy, 0.01f);

        for (int j = 0; j <= steps; j++)
        {
            float a = 2.0f * PI * j / steps;

            float along = cosf(a) * petalLength;
            float side = sinf(a) * petalWidth;

            float px =
                cx + ux * along + tx * side;

            float py =
                cy + uy * along + ty * side;

            glVertex3f(px, py, 0.01f);
        }

        glEnd();
    }

    // Flower center: smaller and darker at night
    if (!nightMode)
        glColor3f(1.0f, 0.82f, 0.28f);
    else
        glColor3f(0.42f, 0.31f, 0.11f);

    glBegin(GL_TRIANGLE_FAN);

    glVertex3f(0.0f, 0.0f, 0.04f);

    float centerRadius = flower.size * 0.22f;

    for (int j = 0; j <= steps; j++)
    {
        float a = 2.0f * PI * j / steps;

        glVertex3f(
            cosf(a) * centerRadius,
            sinf(a) * centerRadius,
            0.04f
        );
    }

    glEnd();

    glPopMatrix();
}
void Environment::DrawFlowers(bool nightMode)
{
    glPushAttrib(
        GL_ENABLE_BIT |
        GL_CURRENT_BIT
    );

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_FOG);

    for (int i = 0; i < 24; i++)
    {
        DrawOneFlower(flowers[i], nightMode);
    }

    glPopAttrib();
}
// Draw the short road and the main horizontal street
// Draw the connecting road and a limited section of the main street
// Flat road rectangle split into small quads for lighting.
static void DrawRoadPatch(float x1, float x2, float z1, float z2,
    float y, float textureScale)
{
    const float u1 = x1 / textureScale, u2 = x2 / textureScale;
    const float v1 = z1 / textureScale, v2 = z2 / textureScale;
    const float p0[5] = { x1, y, z1, u1, v1 };
    const float p1[5] = { x2, y, z1, u2, v1 };
    const float p2[5] = { x2, y, z2, u2, v2 };
    const float p3[5] = { x1, y, z2, u1, v2 };

    DrawLitSurface(p0, p1, p2, p3,
        (int)(x2 - x1) + 1, (int)(z2 - z1) + 1);
}
void Environment::DrawRoads()
{
    const float roadY = 0.05f;

    // Short road connecting the plaza to the main street
    const float branchWidth = 7.0f;
    const float branchStartZ = 21.5f;
    const float branchEndZ = 34.0f;

    // Limited main street section
    const float mainStreetMinX = -45.0f;   // لجوّا حقل القناديل
    const float mainStreetMaxX =  30.0f;

    const float mainStreetMinZ = 30.0f;
	const float mainStreetMaxZ = 38.0f;

    const float textureScale = 12.0f;

    glPushAttrib(
        GL_ENABLE_BIT |
        GL_CURRENT_BIT |
        GL_TEXTURE_BIT
    );

    // The asphalt follows the world lights (no fog, as before)
    glEnable(GL_LIGHTING);
    glDisable(GL_FOG);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, asphaltTexture);

    glTexEnvi(
        GL_TEXTURE_ENV,
        GL_TEXTURE_ENV_MODE,
        GL_MODULATE
    );

    glColor3f(1.0f, 1.0f, 1.0f);
    glNormal3f(0.0f, 1.0f, 0.0f);

    // Short connecting road
    DrawRoadPatch(-branchWidth / 2.0f, branchWidth / 2.0f,
        branchStartZ, branchEndZ, roadY, textureScale);

    // Main horizontal street
    DrawRoadPatch(mainStreetMinX, mainStreetMaxX,
        mainStreetMinZ, mainStreetMaxZ, roadY, textureScale);

    glPopAttrib();
}
// Draw Krusty Krab roadside sign
void Environment::DrawRestaurantSign()
{
    glPushAttrib(
        GL_ENABLE_BIT |
        GL_CURRENT_BIT |
        GL_TEXTURE_BIT
    );

    // The sign follows the world lights
    glEnable(GL_LIGHTING);
    glColor3f(1.0f, 1.0f, 1.0f);
    glDisable(GL_FOG);

    signModel.Draw();

    glPopAttrib();
}
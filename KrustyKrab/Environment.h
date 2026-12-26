#pragma once
#include "Model_3DS.h"

#include <glu.h>

class Environment
{
public:

    Environment();
    ~Environment();

    bool Initialize();

    void Update(float deltaTime);

    // Background
    void DrawBackground(bool nightMode);

    // 3D Environment
    void DrawWorld(bool nightMode);


private:

    int sandTexture;
	int asphaltTexture;
	// Water Background
	void DrawWaterBackground(bool nightMode);

    // Seabed
    float GetSeabedHeight(float x, float z) const;
    void DrawSeabed();
	void DrawConcretePlaza();
	void DrawRoads();
	// Krusty Krab roadside sign
	Model_3DS signModel;
	void DrawRestaurantSign();

    // Sun Rays
    struct SunRay
    {
        float x, z;
        float slantX, slantZ;
        float topRadius, bottomRadius;
        float patchRadiusX, patchRadiusZ;
        float strength;
        float rotation;
    };

    void DrawSunRays(bool nightMode);

    void DrawRayShell(
        const SunRay& ray,
        float topWidth,
        float bottomWidth,
        float alpha
    );

    void DrawSunPatch(const SunRay& ray);


    // Bubbles
    struct Bubble
    {
        float x, y, z;
        float radius;
        float speed;
        float alpha;
    };

    Bubble bubbles[30];

    GLUquadric* bubbleQuadric;

    void InitializeBubbles();
    void ResetBubble(int index);
    void DrawBubbles();
	// Cartoon Sky Flowers

	struct SkyFlower
	{
		float x, y, z;
		float size;
		float rotation;
		int colorType;
	};

	SkyFlower flowers[24];

	void InitializeFlowers();
	void DrawFlowers(bool nightMode);

	void DrawOneFlower(
		const SkyFlower& flower,
		bool nightMode
);
	};
#pragma once

#include <windows.h>
#include <gl.h>
#include <glu.h>

class RocketPad
{
public:
    RocketPad();
    ~RocketPad();

    bool Initialize();
    void Update(float deltaTime);
    void Draw();

    void Launch();
    void Reset();
    bool Blocks(float x, float y, float z) const;

private:
    bool launched;
    float flightTime;
    int asphaltTexture;
    int metalTexture;
    GLUquadric* quadric;

    void DrawStreet();
    void DrawPlatform();
    void DrawTower();
    void DrawRocket();
    void DrawBox(float x, float y, float z, float w, float h, float d);
};

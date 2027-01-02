#pragma once

#include <windows.h>
#include <gl.h>
#include <vector>

#include "Vehicles.h"
#include "../Restaurant/SwingDoor.h"

// =====================================================
// The sea port: entrance, harbor office, pier, water,
// crane, lighthouse and the water vehicles.
// =====================================================
class Marina
{
public:
    Marina();
    ~Marina();

    bool Initialize();                       // after OpenGL is ready
    void Update(float deltaTime);
    void Draw(bool nightMode);               // world coordinates

    // F: office door / submarine hatch.
    void Interact(float x, float z);
    void ToggleLamp()     { lampOn = !lampOn; }          // G
    void ToggleCurtains() { curtainsClosed = !curtainsClosed; }  // H

    void SetCollision(bool on) { collisionOn = on; }
    void Collide(float oldX, float oldY, float oldZ,
                 float& x, float& y, float& z) const;
    // Camera position: sounds and pushing the ball.
    void UpdatePlayer(float x, float y, float z);

private:
    struct Box { float x1, x2, y2, z1, z2; int door; };
    struct Floater { float x, z, vx, vz, homeX, homeZ; };
    enum { NO_DOOR = -1, OFFICE_DOOR, HATCH };
    enum { BUOYS = 6 };

    void BuildCollision();
    void AddBox(float x1, float x2, float y2, float z1, float z2,
                int door = NO_DOOR);
    bool Blocked(float ox, float oz, float x, float y, float z) const;

    void DrawStatic() const;                 // stored in a display list
    void DrawOfficeShell() const;
    void DrawOfficeFurniture() const;
    void DrawMoving() const;                 // opaque moving parts
    void DrawVehicles() const;
    void DrawReflection();
    void DrawTransparent(bool nightMode) const;
    void SetLights(bool nightMode) const;

    MotorBoat motorBoat;
    PufferBoat pufferBoat;
    SailBoat sailBoat;
    Submarine submarine;

    SwingDoor officeDoor, hatch;
    std::vector<Box> boxes;
    Floater buoys[BUOYS];
    Floater ball;

    int woodTexture, pillarTexture, metalTexture, doorTexture,
        asphaltTexture;
    GLuint staticList;
    float time, curtain, soundTimer;
    bool collisionOn, lampOn, curtainsClosed, soundPlaying;
};

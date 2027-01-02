#pragma once

#include <windows.h>
#include <gl.h>

// =====================================================
// Water vehicles. Vehicle is the base class: it knows how
// to bob on the water; each child draws its own body.
// =====================================================
class Vehicle
{
public:
    Vehicle();
    virtual ~Vehicle() {}

    virtual void Update(float deltaTime);
    void Draw() const;                  // marina coordinates
    float X() const { return x; }
    float Z() const { return z; }

protected:
    virtual void DrawBody() const = 0;  // bow towards +X
    float x, z, yaw, time;
};

// A vehicle sailing around an ellipse.
class CruisingVehicle : public Vehicle
{
public:
    CruisingVehicle(float cx, float cz, float rx, float rz, float speed);
    virtual void Update(float deltaTime);

private:
    float centerX, centerZ, radiusX, radiusZ, speed, angle;
};

class MotorBoat : public CruisingVehicle
{
public:
    MotorBoat();
protected:
    virtual void DrawBody() const;
};

// A passenger boat shaped like a puffer fish.
class PufferBoat : public CruisingVehicle
{
public:
    PufferBoat();
protected:
    virtual void DrawBody() const;
};

class SailBoat : public Vehicle
{
public:
    SailBoat();
protected:
    virtual void DrawBody() const;
};

// Yellow submarine docked at the pier; you can walk inside.
class Submarine
{
public:
    Submarine() : time(0) {}
    void Update(float deltaTime) { time += deltaTime; }
    void Draw(float hatchAngle) const;
    void DrawGlass() const;             // transparent: draw last

private:
    void DrawShell(float scale, bool hatchOnly, bool inside) const;
    void DrawInterior() const;
    float time;
};

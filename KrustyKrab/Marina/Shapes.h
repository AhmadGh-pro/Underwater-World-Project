#pragma once

#include <windows.h>
#include <gl.h>

// Basic shapes built by hand (no ready models).
namespace Shapes
{
    // Box between two corners. tile = world units per texture repeat.
    void Box(float x1, float x2, float y1, float y2, float z1, float z2,
             float tile = 2.0f);
    // Vertical cylinder (r1 bottom, r2 top) with caps.
    void Cylinder(float x, float y1, float z, float r1, float r2,
                  float y2, int slices = 16);
    void Ellipsoid(float x, float y, float z, float rx, float ry, float rz,
                   int slices = 20, int stacks = 14);
    // Ring in the XY plane.
    void Torus(float x, float y, float z, float radius, float tube);
    void Quad(const float a[3], const float b[3],
              const float c[3], const float d[3]);
}

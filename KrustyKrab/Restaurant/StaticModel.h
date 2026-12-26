#pragma once

#include <windows.h>
#include <gl.h>
#include <vector>

// =====================================================
// A textured model loaded from a .mdl file.
// The model is 1 unit tall, stands on y = 0 and faces +Z.
// =====================================================
class StaticModel
{
public:
    StaticModel() : displayList(0) {}

    bool Load(const char* folder, const char* fileName);

    // yaw: rotation around the vertical axis, in degrees.
    void Draw(float x, float y, float z, float yaw, float height) const;

private:
    struct Part
    {
        int texture;
        std::vector<float> data;   // x y z  nx ny nz  u v
    };

    std::vector<Part> parts;
    mutable GLuint displayList;    // built on the first Draw
};

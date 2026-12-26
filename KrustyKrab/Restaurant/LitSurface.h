#pragma once

#include <windows.h>
#include <gl.h>

// =====================================================
// A textured quad split into a grid of small quads.
// OpenGL computes lighting at the vertices only, so large
// surfaces need many vertices to show lamps correctly.
// Corners go counter-clockwise: p0, p1, p2, p3.
// Each corner is { x, y, z, u, v }. Set the normal first.
// =====================================================
inline void DrawLitSurface(
    const float p0[5], const float p1[5],
    const float p2[5], const float p3[5],
    int columns, int rows)
{
    glBegin(GL_QUADS);

    for (int j = 0; j < rows; j++)
    {
        for (int i = 0; i < columns; i++)
        {
            const float s[4] = { (float)i, (float)(i + 1), (float)(i + 1), (float)i };
            const float t[4] = { (float)j, (float)j, (float)(j + 1), (float)(j + 1) };

            for (int k = 0; k < 4; k++)
            {
                const float a = s[k] / columns;
                const float b = t[k] / rows;
                float v[5];

                for (int c = 0; c < 5; c++)
                {
                    const float low  = p0[c] + (p1[c] - p0[c]) * a;
                    const float high = p3[c] + (p2[c] - p3[c]) * a;
                    v[c] = low + (high - low) * b;
                }

                glTexCoord2f(v[3], v[4]);
                glVertex3f(v[0], v[1], v[2]);
            }
        }
    }

    glEnd();
}

#include <math.h>
#include "Shapes.h"

static const float PI = 3.14159265f;

void Shapes::Quad(const float a[3], const float b[3],
                  const float c[3], const float d[3])
{
    const float ux = b[0] - a[0], uy = b[1] - a[1], uz = b[2] - a[2];
    const float vx = d[0] - a[0], vy = d[1] - a[1], vz = d[2] - a[2];
    glBegin(GL_QUADS);
    glNormal3f(uy * vz - uz * vy, uz * vx - ux * vz, ux * vy - uy * vx);
    glTexCoord2f(0, 0); glVertex3fv(a);
    glTexCoord2f(1, 0); glVertex3fv(b);
    glTexCoord2f(1, 1); glVertex3fv(c);
    glTexCoord2f(0, 1); glVertex3fv(d);
    glEnd();
}

void Shapes::Box(float x1, float x2, float y1, float y2, float z1, float z2,
                 float tile)
{
    const float w = (x2 - x1) / tile, h = (y2 - y1) / tile,
                d = (z2 - z1) / tile;
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);
    glTexCoord2f(0, 0); glVertex3f(x1, y1, z2);
    glTexCoord2f(w, 0); glVertex3f(x2, y1, z2);
    glTexCoord2f(w, h); glVertex3f(x2, y2, z2);
    glTexCoord2f(0, h); glVertex3f(x1, y2, z2);
    glNormal3f(0, 0, -1);
    glTexCoord2f(0, 0); glVertex3f(x2, y1, z1);
    glTexCoord2f(w, 0); glVertex3f(x1, y1, z1);
    glTexCoord2f(w, h); glVertex3f(x1, y2, z1);
    glTexCoord2f(0, h); glVertex3f(x2, y2, z1);
    glNormal3f(1, 0, 0);
    glTexCoord2f(0, 0); glVertex3f(x2, y1, z2);
    glTexCoord2f(d, 0); glVertex3f(x2, y1, z1);
    glTexCoord2f(d, h); glVertex3f(x2, y2, z1);
    glTexCoord2f(0, h); glVertex3f(x2, y2, z2);
    glNormal3f(-1, 0, 0);
    glTexCoord2f(0, 0); glVertex3f(x1, y1, z1);
    glTexCoord2f(d, 0); glVertex3f(x1, y1, z2);
    glTexCoord2f(d, h); glVertex3f(x1, y2, z2);
    glTexCoord2f(0, h); glVertex3f(x1, y2, z1);
    glNormal3f(0, 1, 0);
    glTexCoord2f(0, 0); glVertex3f(x1, y2, z2);
    glTexCoord2f(w, 0); glVertex3f(x2, y2, z2);
    glTexCoord2f(w, d); glVertex3f(x2, y2, z1);
    glTexCoord2f(0, d); glVertex3f(x1, y2, z1);
    glNormal3f(0, -1, 0);
    glTexCoord2f(0, 0); glVertex3f(x1, y1, z1);
    glTexCoord2f(w, 0); glVertex3f(x2, y1, z1);
    glTexCoord2f(w, d); glVertex3f(x2, y1, z2);
    glTexCoord2f(0, d); glVertex3f(x1, y1, z2);
    glEnd();
}

void Shapes::Cylinder(float x, float y1, float z, float r1, float r2,
                      float y2, int slices)
{
    const float slope = (r1 - r2) / (y2 - y1);
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= slices; i++)
    {
        const float a = 2 * PI * i / slices, c = cosf(a), s = sinf(a);
        glNormal3f(c, slope, s);
        glTexCoord2f((float)i / slices, 1); glVertex3f(x + c * r2, y2, z + s * r2);
        glTexCoord2f((float)i / slices, 0); glVertex3f(x + c * r1, y1, z + s * r1);
    }
    glEnd();

    for (int cap = 0; cap < 2; cap++)
    {
        const float y = cap ? y2 : y1, r = cap ? r2 : r1;
        glNormal3f(0, cap ? 1.0f : -1.0f, 0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(x, y, z);
        for (int i = 0; i <= slices; i++)
        {
            const float a = 2 * PI * i / slices;
            glVertex3f(x + cosf(a) * r, y, z + sinf(a) * r);
        }
        glEnd();
    }
}

void Shapes::Ellipsoid(float x, float y, float z, float rx, float ry,
                       float rz, int slices, int stacks)
{
    for (int j = 0; j < stacks; j++)
    {
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= slices; i++)
        {
            const float a = 2 * PI * i / slices;
            for (int k = 1; k >= 0; k--)
            {
                const float b = -PI / 2 + PI * (j + k) / stacks;
                const float nx = cosf(b) * cosf(a), ny = sinf(b),
                            nz = cosf(b) * sinf(a);
                glNormal3f(nx / rx, ny / ry, nz / rz);
                glVertex3f(x + nx * rx, y + ny * ry, z + nz * rz);
            }
        }
        glEnd();
    }
}

void Shapes::Torus(float x, float y, float z, float radius, float tube)
{
    for (int i = 0; i < 20; i++)
    {
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= 10; j++)
        {
            const float b = 2 * PI * j / 10;
            for (int k = 0; k < 2; k++)
            {
                const float a = 2 * PI * (i + k) / 20;
                const float r = radius + tube * cosf(b);
                glNormal3f(cosf(b) * cosf(a), cosf(b) * sinf(a), sinf(b));
                glVertex3f(x + r * cosf(a), y + r * sinf(a),
                           z + tube * sinf(b));
            }
        }
        glEnd();
    }
}

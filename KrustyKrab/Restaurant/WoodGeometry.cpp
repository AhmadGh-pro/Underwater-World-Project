#include <windows.h>
#include <gl.h>
#include "WoodGeometry.h"

namespace WoodGeometry
{
    // -------------------------------------------------
    // Shared slightly glossy material for wet-looking wood.
    // -------------------------------------------------
    void ApplyWetWoodMaterial()
    {
        GLfloat specular[] = { 0.38f, 0.29f, 0.20f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
        glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 42.0f);
    }

    // -------------------------------------------------
    // Simple solid box. Used for the future metal door and
    // any structural piece that does not need a texture.
    // -------------------------------------------------
    void DrawSolidBox(
        float x1, float y1, float z1,
        float x2, float y2, float z2,
        float red, float green, float blue)
    {
        glPushAttrib(GL_CURRENT_BIT | GL_ENABLE_BIT);
        glDisable(GL_TEXTURE_2D);
        glColor3f(red, green, blue);

        glBegin(GL_QUADS);

        // Front (-Z)
        glNormal3f(0.0f, 0.0f, -1.0f);
        glVertex3f(x1, y1, z1); glVertex3f(x1, y2, z1);
        glVertex3f(x2, y2, z1); glVertex3f(x2, y1, z1);

        // Back (+Z)
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(x2, y1, z2); glVertex3f(x2, y2, z2);
        glVertex3f(x1, y2, z2); glVertex3f(x1, y1, z2);

        // Right (+X)
        glNormal3f(1.0f, 0.0f, 0.0f);
        glVertex3f(x2, y1, z1); glVertex3f(x2, y2, z1);
        glVertex3f(x2, y2, z2); glVertex3f(x2, y1, z2);

        // Left (-X)
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glVertex3f(x1, y1, z2); glVertex3f(x1, y2, z2);
        glVertex3f(x1, y2, z1); glVertex3f(x1, y1, z1);

        // Top (+Y)
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(x1, y2, z1); glVertex3f(x1, y2, z2);
        glVertex3f(x2, y2, z2); glVertex3f(x2, y2, z1);

        // Bottom (-Y)
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(x1, y1, z2); glVertex3f(x1, y1, z1);
        glVertex3f(x2, y1, z1); glVertex3f(x2, y1, z2);

        glEnd();
        glPopAttrib();
    }

    // -------------------------------------------------
    // Textured wooden box for roof-style wood.
    // The caller supplies one tint so roof and rear wall
    // can keep exactly the same brown tone.
    // -------------------------------------------------
    void DrawTexturedWoodBox(
        float x1, float y1, float z1,
        float x2, float y2, float z2,
        int textureID,
        float red, float green, float blue,
        float textureScale)
    {
        if (textureID < 0)
            return;

        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT);

        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        ApplyWetWoodMaterial();
        glColor3f(red, green, blue);

        glBegin(GL_QUADS);

        // Front
        glNormal3f(0.0f, 0.0f, -1.0f);
        glTexCoord2f(x1 * textureScale, y1 * textureScale); glVertex3f(x1, y1, z1);
        glTexCoord2f(x1 * textureScale, y2 * textureScale); glVertex3f(x1, y2, z1);
        glTexCoord2f(x2 * textureScale, y2 * textureScale); glVertex3f(x2, y2, z1);
        glTexCoord2f(x2 * textureScale, y1 * textureScale); glVertex3f(x2, y1, z1);

        // Back
        glNormal3f(0.0f, 0.0f, 1.0f);
        glTexCoord2f(x2 * textureScale, y1 * textureScale); glVertex3f(x2, y1, z2);
        glTexCoord2f(x2 * textureScale, y2 * textureScale); glVertex3f(x2, y2, z2);
        glTexCoord2f(x1 * textureScale, y2 * textureScale); glVertex3f(x1, y2, z2);
        glTexCoord2f(x1 * textureScale, y1 * textureScale); glVertex3f(x1, y1, z2);

        // Right
        glNormal3f(1.0f, 0.0f, 0.0f);
        glTexCoord2f(z1 * textureScale, y1 * textureScale); glVertex3f(x2, y1, z1);
        glTexCoord2f(z1 * textureScale, y2 * textureScale); glVertex3f(x2, y2, z1);
        glTexCoord2f(z2 * textureScale, y2 * textureScale); glVertex3f(x2, y2, z2);
        glTexCoord2f(z2 * textureScale, y1 * textureScale); glVertex3f(x2, y1, z2);

        // Left
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glTexCoord2f(z2 * textureScale, y1 * textureScale); glVertex3f(x1, y1, z2);
        glTexCoord2f(z2 * textureScale, y2 * textureScale); glVertex3f(x1, y2, z2);
        glTexCoord2f(z1 * textureScale, y2 * textureScale); glVertex3f(x1, y2, z1);
        glTexCoord2f(z1 * textureScale, y1 * textureScale); glVertex3f(x1, y1, z1);

        // Top
        glNormal3f(0.0f, 1.0f, 0.0f);
        glTexCoord2f(x1 * textureScale, z1 * textureScale); glVertex3f(x1, y2, z1);
        glTexCoord2f(x1 * textureScale, z2 * textureScale); glVertex3f(x1, y2, z2);
        glTexCoord2f(x2 * textureScale, z2 * textureScale); glVertex3f(x2, y2, z2);
        glTexCoord2f(x2 * textureScale, z1 * textureScale); glVertex3f(x2, y2, z1);

        // Bottom
        glNormal3f(0.0f, -1.0f, 0.0f);
        glTexCoord2f(x1 * textureScale, z2 * textureScale); glVertex3f(x1, y1, z2);
        glTexCoord2f(x1 * textureScale, z1 * textureScale); glVertex3f(x1, y1, z1);
        glTexCoord2f(x2 * textureScale, z1 * textureScale); glVertex3f(x2, y1, z1);
        glTexCoord2f(x2 * textureScale, z2 * textureScale); glVertex3f(x2, y1, z2);

        glEnd();
        glPopAttrib();
    }

    // -------------------------------------------------
    // Textured support beam/column box using woodpilars.bmp.
    // Texture repeats according to the dimensions of each face.
    // -------------------------------------------------
    void DrawTexturedPillarBox(
        float x1, float y1, float z1,
        float x2, float y2, float z2,
        int textureID,
        float textureScale)
    {
        if (textureID < 0)
            return;

        float sx = x2 - x1;
        float sy = y2 - y1;
        float sz = z2 - z1;

        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        ApplyWetWoodMaterial();
        glColor3f(1.0f, 1.0f, 1.0f);

        glBegin(GL_QUADS);

        // Front
        glNormal3f(0.0f, 0.0f, -1.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x1, y1, z1);
        glTexCoord2f(0.0f, sy * textureScale); glVertex3f(x1, y2, z1);
        glTexCoord2f(sx * textureScale, sy * textureScale); glVertex3f(x2, y2, z1);
        glTexCoord2f(sx * textureScale, 0.0f); glVertex3f(x2, y1, z1);

        // Back
        glNormal3f(0.0f, 0.0f, 1.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x2, y1, z2);
        glTexCoord2f(0.0f, sy * textureScale); glVertex3f(x2, y2, z2);
        glTexCoord2f(sx * textureScale, sy * textureScale); glVertex3f(x1, y2, z2);
        glTexCoord2f(sx * textureScale, 0.0f); glVertex3f(x1, y1, z2);

        // Right
        glNormal3f(1.0f, 0.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x2, y1, z1);
        glTexCoord2f(0.0f, sy * textureScale); glVertex3f(x2, y2, z1);
        glTexCoord2f(sz * textureScale, sy * textureScale); glVertex3f(x2, y2, z2);
        glTexCoord2f(sz * textureScale, 0.0f); glVertex3f(x2, y1, z2);

        // Left
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x1, y1, z2);
        glTexCoord2f(0.0f, sy * textureScale); glVertex3f(x1, y2, z2);
        glTexCoord2f(sz * textureScale, sy * textureScale); glVertex3f(x1, y2, z1);
        glTexCoord2f(sz * textureScale, 0.0f); glVertex3f(x1, y1, z1);

        // Top
        glNormal3f(0.0f, 1.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x1, y2, z1);
        glTexCoord2f(0.0f, sz * textureScale); glVertex3f(x1, y2, z2);
        glTexCoord2f(sx * textureScale, sz * textureScale); glVertex3f(x2, y2, z2);
        glTexCoord2f(sx * textureScale, 0.0f); glVertex3f(x2, y2, z1);

        // Bottom
        glNormal3f(0.0f, -1.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(x1, y1, z2);
        glTexCoord2f(0.0f, sz * textureScale); glVertex3f(x1, y1, z1);
        glTexCoord2f(sx * textureScale, sz * textureScale); glVertex3f(x2, y1, z1);
        glTexCoord2f(sx * textureScale, 0.0f); glVertex3f(x2, y1, z2);

        glEnd();
        glPopAttrib();
    }
}

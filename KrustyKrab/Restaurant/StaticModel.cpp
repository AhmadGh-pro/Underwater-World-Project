#include <windows.h>
#include <gl.h>
#include <stdio.h>
#include <string.h>

#include "StaticModel.h"
#include "../texture.h"

bool StaticModel::Load(const char* folder, const char* fileName)
{
    parts.clear();
    displayList = 0;

    char path[260];
    sprintf(path, "%s/%s", folder, fileName);

    FILE* file = fopen(path, "rb");
    if (!file)
        return false;

    char magic[4];
    int partCount = 0;
    bool ok = fread(magic, 1, 4, file) == 4 &&
              memcmp(magic, "MDL1", 4) == 0 &&
              fread(&partCount, 4, 1, file) == 1;

    for (int i = 0; ok && i < partCount; i++)
    {
        char textureName[33] = { 0 };
        int vertexCount = 0;

        ok = fread(textureName, 1, 32, file) == 32 &&
             fread(&vertexCount, 4, 1, file) == 1 &&
             vertexCount > 0;
        if (!ok)
            break;

        parts.push_back(Part());
        Part& part = parts.back();

        part.data.resize(vertexCount * 8);
        ok = fread(&part.data[0], sizeof(float), part.data.size(), file)
             == part.data.size();

        sprintf(path, "%s/%s", folder, textureName);
        part.texture = LoadTexture(path);
    }

    fclose(file);

    if (!ok)
        parts.clear();

    return ok;
}

void StaticModel::Draw(float x, float y, float z, float yaw, float height) const
{
    if (parts.empty())
        return;

    // Send the triangles to the graphics card once only.
    if (!glIsList(displayList))
    {
        displayList = glGenLists(1);
        glNewList(displayList, GL_COMPILE);

        for (size_t i = 0; i < parts.size(); i++)
        {
            const std::vector<float>& d = parts[i].data;

            glBindTexture(GL_TEXTURE_2D, parts[i].texture);
            glBegin(GL_TRIANGLES);
            for (size_t v = 0; v < d.size(); v += 8)
            {
                glNormal3f(d[v + 3], d[v + 4], d[v + 5]);
                glTexCoord2f(d[v + 6], d[v + 7]);
                glVertex3f(d[v], d[v + 1], d[v + 2]);
            }
            glEnd();
        }

        glEndList();
    }

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glPushMatrix();

    glEnable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);
    glDisable(GL_CULL_FACE);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glColor3f(1.0f, 1.0f, 1.0f);

    glTranslatef(x, y, z);
    glRotatef(yaw, 0.0f, 1.0f, 0.0f);
    glScalef(height, height, height);
    glCallList(displayList);

    glPopMatrix();
    glPopAttrib();
}

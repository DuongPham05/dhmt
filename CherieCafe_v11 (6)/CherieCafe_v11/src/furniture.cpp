#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <cmath>
#include "../include/primitives.h"
#include "../include/config.h"
#include "../include/furniture.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void drawChair(float cx, float cz, float angleDeg)
{
    glPushMatrix();
    glTranslatef(cx, 0.0f, cz);
    glRotatef(angleDeg, 0, 1, 0);

    float lx[] = {-0.17f,  0.17f, -0.17f,  0.17f};
    float lz[] = {-0.17f, -0.17f,  0.17f,  0.17f};
    setMaterial(0.36f, 0.22f, 0.09f, 0.15f, 20.0f);
    for(int i = 0; i < 4; i++)
        drawCylinder(lx[i], 0.0f, lz[i], 0.022f, 0.022f, 0.46f, 10);

    for(int i = 0; i < 2; i++)
        drawBox(lx[i]-0.015f, 0.20f, lz[i], 0.03f, 0.03f, fabsf(lz[i+2]-lz[i]));
    drawBox(lx[0], 0.20f, lz[0]-0.015f, lx[1]-lx[0], 0.03f, 0.03f);
    drawBox(lx[2], 0.20f, lz[2]-0.015f, lx[3]-lx[2], 0.03f, 0.03f);

    setMaterial(0.52f, 0.32f, 0.14f, 0.2f, 20.0f);
    drawBox(-0.21f, 0.46f, -0.21f, 0.42f, 0.05f, 0.42f);
    setMaterial(0.58f, 0.36f, 0.16f, 0.15f, 12.0f);
    drawBox(-0.19f, 0.51f, -0.19f, 0.38f, 0.04f, 0.38f);

    setMaterial(0.36f, 0.22f, 0.09f, 0.15f, 20.0f);
    drawBox(-0.19f, 0.55f, -0.22f, 0.035f, 0.42f, 0.035f);
    drawBox( 0.155f, 0.55f, -0.22f, 0.035f, 0.42f, 0.035f);
    setMaterial(0.42f, 0.26f, 0.11f, 0.2f, 24.0f);
    drawBox(-0.19f, 0.65f, -0.22f, 0.38f, 0.025f, 0.025f);
    drawBox(-0.19f, 0.78f, -0.22f, 0.38f, 0.025f, 0.025f);
    drawBox(-0.19f, 0.91f, -0.22f, 0.38f, 0.040f, 0.025f);

    glPopMatrix();
}

void drawRoundTable(float cx, float cz)
{
    setMaterial(0.38f, 0.23f, 0.10f, 0.2f, 32.0f);
    drawCylinder(cx, 0.0f, cz, 0.055f, 0.055f, 0.74f, 14);

    setMaterial(0.35f, 0.21f, 0.09f, 0.15f, 24.0f);
    drawBox(cx-0.28f, 0.03f, cz-0.05f, 0.56f, 0.045f, 0.10f);
    drawBox(cx-0.05f, 0.03f, cz-0.28f, 0.10f, 0.045f, 0.56f);

    setMaterial(0.58f, 0.38f, 0.16f, 0.30f, 40.0f);
    drawCylinder(cx, 0.695f, cz, 0.50f, 0.50f, 0.045f, 32);
    setMaterial(0.70f, 0.48f, 0.20f, 0.40f, 56.0f);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-1.0f, -1.0f);
    drawDisk(cx, 0.740f, cz, 0.498f, 32);
    glDisable(GL_POLYGON_OFFSET_FILL);
}

void drawRoundTableSet(float cx, float cz)
{
    drawRoundTable(cx, cz);
    float d = 1.20f;
    drawChair(cx,     cz - d,   0.0f);
    drawChair(cx,     cz + d, 180.0f);
    drawChair(cx - d, cz,      90.0f);
    drawChair(cx + d, cz,     270.0f);
}

void drawModernChair(float cx, float cz, float angleDeg)
{
    glPushMatrix();
    glTranslatef(cx, 0.0f, cz);
    glRotatef(angleDeg, 0, 1, 0);

    setMaterial(0.55f, 0.34f, 0.14f, 0.25f, 32.0f);
    drawCylinder(-0.175f, 0.0f, -0.175f, 0.024f, 0.015f, 0.46f, 10);
    drawCylinder( 0.175f, 0.0f, -0.175f, 0.024f, 0.015f, 0.46f, 10);
    drawCylinder(-0.175f, 0.0f,  0.175f, 0.024f, 0.015f, 0.46f, 10);
    drawCylinder( 0.175f, 0.0f,  0.175f, 0.024f, 0.015f, 0.46f, 10);

    setMaterial(0.50f, 0.30f, 0.12f, 0.2f, 24.0f);
    drawBox(-0.163f, 0.17f, -0.175f, 0.326f, 0.020f, 0.020f);
    drawBox(-0.163f, 0.17f,  0.155f, 0.326f, 0.020f, 0.020f);
    drawBox(-0.175f, 0.19f, -0.163f, 0.020f, 0.020f, 0.326f);
    drawBox( 0.155f, 0.19f, -0.163f, 0.020f, 0.020f, 0.326f);

    setMaterial(0.68f, 0.44f, 0.18f, 0.30f, 36.0f);
    drawBox(-0.215f, 0.46f, -0.215f, 0.43f, 0.042f, 0.43f);
    setMaterial(0.74f, 0.50f, 0.22f, 0.28f, 40.0f);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-1.0f, -1.0f);
    glBegin(GL_QUADS);
      glNormal3f(0,1,0);
      glVertex3f(-0.200f, 0.503f, -0.200f);
      glVertex3f( 0.200f, 0.503f, -0.200f);
      glVertex3f( 0.200f, 0.503f,  0.200f);
      glVertex3f(-0.200f, 0.503f,  0.200f);
    glEnd();
    glDisable(GL_POLYGON_OFFSET_FILL);

    setMaterial(0.55f, 0.34f, 0.14f, 0.25f, 32.0f);
    drawCylinder(-0.165f, 0.46f, -0.215f, 0.020f, 0.016f, 0.50f, 10);
    drawCylinder( 0.165f, 0.46f, -0.215f, 0.020f, 0.016f, 0.50f, 10);

    setMaterial(0.64f, 0.40f, 0.16f, 0.25f, 28.0f);
    drawBox(-0.090f, 0.52f, -0.218f, 0.026f, 0.32f, 0.020f);
    drawBox(-0.013f, 0.52f, -0.218f, 0.026f, 0.32f, 0.020f);
    drawBox( 0.064f, 0.52f, -0.218f, 0.026f, 0.32f, 0.020f);

    setMaterial(0.70f, 0.46f, 0.20f, 0.30f, 40.0f);
    drawBox(-0.175f, 0.84f, -0.225f, 0.35f, 0.055f, 0.026f);

    glPopMatrix();
}

void drawModernTable(float cx, float cz)
{
    float tableH = 0.72f;

    setMaterial(0.55f, 0.34f, 0.14f, 0.25f, 32.0f);
    drawCylinder(cx, 0.0f, cz, 0.050f, 0.032f, tableH - 0.06f, 12);

    setMaterial(0.50f, 0.30f, 0.12f, 0.22f, 28.0f);
    for(int i = 0; i < 3; i++){
        float a  = (float)i * 2.0f * (float)M_PI / 3.0f;
        float ex = cx + 0.36f * cosf(a);
        float ez = cz + 0.36f * sinf(a);
        float dx = ex - cx, dz = ez - cz;
        glPushMatrix();
          glTranslatef(cx, 0.04f, cz);
          float ay = atan2f(dz, dx) * 180.0f / (float)M_PI;
          glRotatef(ay, 0, 1, 0);
          glRotatef(-8.0f, 0, 0, 1);
          drawCylinder(0.0f, 0.0f, 0.0f, 0.025f, 0.018f, 0.40f, 8);
        glPopMatrix();
        setMaterial(0.55f, 0.34f, 0.14f, 0.20f, 24.0f);
        drawDisk(ex, 0.010f, ez, 0.045f, 10);
        setMaterial(0.50f, 0.30f, 0.12f, 0.22f, 28.0f);
    }

    setMaterial(0.58f, 0.36f, 0.15f, 0.30f, 40.0f);
    drawCylinder(cx, tableH - 0.045f, cz, 0.48f, 0.48f, 0.045f, 32);
    setMaterial(0.72f, 0.50f, 0.22f, 0.38f, 52.0f);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-1.0f, -1.0f);
    drawDisk(cx, tableH, cz, 0.478f, 32);
    glDisable(GL_POLYGON_OFFSET_FILL);
}

void drawModernTableSet(float cx, float cz)
{
    drawModernTable(cx, cz);
    float d = 1.18f;
    drawModernChair(cx,     cz - d,   0.0f);
    drawModernChair(cx,     cz + d, 180.0f);
    drawModernChair(cx - d, cz,      270.0f);
    drawModernChair(cx + d, cz,       90.0f);
    drawCoffeeCup(cx, 0.72f + 0.04f, cz);
}

void drawBarStools(float cx, float cz, int count, float spacing)
{
    for(int i = 0; i < count; i++){
        float gx = cx + i * spacing;
        setMaterial(0.22f, 0.22f, 0.24f, 0.5f, 48.0f);
        drawCylinder(gx, 0.0f, cz, 0.025f, 0.025f, 0.68f, 10);
        drawBox(gx-0.16f, 0.03f, cz-0.02f, 0.32f, 0.022f, 0.04f);
        drawBox(gx-0.02f, 0.03f, cz-0.16f, 0.04f, 0.022f, 0.32f);
        setMaterial(0.45f, 0.28f, 0.12f, 0.2f, 20.0f);
        drawDisk(gx, 0.68f, cz, 0.16f, 16);
        drawCylinder(gx, 0.65f, cz, 0.16f, 0.16f, 0.03f, 16);
    }
}

void drawCoffeeCup(float x, float y, float z)
{
    GLUquadric* q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);
    setMaterial(0.92f, 0.90f, 0.88f, 0.7f, 80.0f);
    glPushMatrix();
      glTranslatef(x, y, z);
      glRotatef(-90, 1, 0, 0);
      gluCylinder(q, 0.038f, 0.048f, 0.09f, 16, 2);
      gluDisk(q, 0.0f, 0.038f, 16, 1);
    glPopMatrix();
    setMaterial(0.22f, 0.12f, 0.06f, 0.1f, 8.0f);
    drawDisk(x, y+0.09f, z, 0.046f, 16);
    setMaterial(0.96f, 0.94f, 0.90f, 0.2f, 16.0f);
    drawDisk(x, y+0.092f, z, 0.026f, 12);
    setMaterial(0.90f, 0.88f, 0.86f, 0.6f, 64.0f);
    drawDisk(x, y, z, 0.082f, 16);
    drawCylinder(x, y-0.007f, z, 0.082f, 0.082f, 0.007f, 16);
    setMaterial(0.90f, 0.88f, 0.86f, 0.6f, 64.0f);
    glPushMatrix();
      glTranslatef(x+0.060f, y+0.038f, z);
      glutSolidTorus(0.009f, 0.026f, 7, 12);
    glPopMatrix();
    gluDeleteQuadric(q);
}

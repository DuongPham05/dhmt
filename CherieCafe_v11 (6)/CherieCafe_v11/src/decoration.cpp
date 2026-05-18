#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <cmath>
#include "../include/primitives.h"
#include "../include/config.h"
#include "../include/decoration.h"
#include "../include/furniture.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static void drawCornerShelf(float cx, float cz, float faceAngle)
{
    glPushMatrix();
    glTranslatef(cx, 0.0f, cz);
    glRotatef(faceAngle, 0, 1, 0);

    setMaterial(0.26f, 0.16f, 0.07f, 0.12f, 16.0f);
    drawBox(-0.35f, 0.0f, 0.0f, 0.70f, 1.60f, 0.07f);

    setMaterial(0.42f, 0.26f, 0.10f, 0.2f, 20.0f);
    drawBox(-0.33f, 0.35f, 0.07f, 0.66f, 0.033f, 0.26f);
    drawBox(-0.33f, 0.85f, 0.07f, 0.66f, 0.033f, 0.26f);
    drawBox(-0.33f, 1.35f, 0.07f, 0.66f, 0.033f, 0.26f);

    setMaterial(0.26f, 0.16f, 0.07f, 0.10f, 12.0f);
    drawBox(-0.35f, 0.0f, 0.07f, 0.055f, 1.60f, 0.26f);
    drawBox( 0.295f, 0.0f, 0.07f, 0.055f, 1.60f, 0.26f);

    setMaterial(0.70f, 0.20f, 0.20f, 0.1f, 8.0f);
    drawBox(-0.28f, 0.39f, 0.08f, 0.09f, 0.18f, 0.06f);
    setMaterial(0.20f, 0.45f, 0.65f, 0.1f, 8.0f);
    drawBox(-0.17f, 0.39f, 0.08f, 0.09f, 0.20f, 0.06f);
    setMaterial(0.65f, 0.55f, 0.20f, 0.1f, 8.0f);
    drawBox(-0.06f, 0.39f, 0.08f, 0.07f, 0.16f, 0.06f);
    setMaterial(0.50f, 0.32f, 0.14f, 0.1f, 8.0f);
    drawCylinder(0.20f, 0.385f, 0.18f, 0.050f, 0.060f, 0.072f, 10);
    setMaterial(0.22f, 0.58f, 0.22f, 0.05f, 8.0f);
    glPushMatrix();
      glTranslatef(0.20f, 0.50f, 0.18f);
      glutSolidSphere(0.075f, 8, 8);
    glPopMatrix();

    setMaterial(0.62f, 0.45f, 0.28f, 0.4f, 48.0f);
    drawCylinder(-0.22f, 0.885f, 0.20f, 0.048f, 0.036f, 0.16f, 10);
    drawDisk(-0.22f, 0.885f, 0.20f, 0.048f, 10);
    setMaterial(0.92f, 0.78f, 0.30f, 0.2f, 16.0f);
    drawCylinder(0.08f, 0.885f, 0.20f, 0.028f, 0.028f, 0.10f, 8);
    setEmissiveMaterial(1.0f, 0.9f, 0.3f, 0.5f, 0.4f, 0.1f);
    glPushMatrix();
      glTranslatef(0.08f, 0.995f, 0.20f);
      glutSolidSphere(0.015f, 7, 7);
    glPopMatrix();
    {GLfloat ne[]={0,0,0,1}; glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, ne);}

    setMaterial(0.20f, 0.14f, 0.08f, 0.3f, 24.0f);
    drawBox(-0.25f, 1.39f, 0.08f, 0.20f, 0.25f, 0.055f);
    setMaterial(0.75f, 0.60f, 0.40f, 0.1f, 8.0f);
    drawBox(-0.23f, 1.41f, 0.08f, 0.16f, 0.21f, 0.018f);
    setMaterial(0.48f, 0.30f, 0.12f, 0.1f, 8.0f);
    drawCylinder(0.16f, 1.385f, 0.20f, 0.046f, 0.055f, 0.060f, 8);
    setMaterial(0.28f, 0.65f, 0.28f, 0.05f, 8.0f);
    glPushMatrix();
      glTranslatef(0.16f, 1.47f, 0.20f);
      glutSolidSphere(0.062f, 8, 8);
    glPopMatrix();

    glPopMatrix();
}

static void drawPottedPlant(float cx, float cz, float height)
{
    setMaterial(0.55f, 0.35f, 0.18f, 0.15f, 16.0f);
    drawCylinder(cx, 0.0f, cz, 0.16f, 0.20f, 0.22f, 14);
    setMaterial(0.38f, 0.55f, 0.30f, 0.05f, 8.0f);
    drawDisk(cx, 0.22f, cz, 0.20f, 14);
    setMaterial(0.32f, 0.22f, 0.12f, 0.1f, 8.0f);
    drawCylinder(cx, 0.22f, cz, 0.038f, 0.022f, height*0.58f, 8);
    setMaterial(0.22f, 0.58f, 0.22f, 0.05f, 8.0f);
    glPushMatrix();
      glTranslatef(cx, 0.22f+height*0.58f, cz);
      glutSolidSphere(height*0.24f, 12, 12);
    glPopMatrix();
    setMaterial(0.18f, 0.50f, 0.18f, 0.05f, 8.0f);
    glPushMatrix();
      glTranslatef(cx-height*0.07f, 0.22f+height*0.52f, cz+height*0.07f);
      glutSolidSphere(height*0.16f, 10, 10);
    glPopMatrix();
}

static void drawHangingPlant(float cx, float cy, float cz)
{
    setMaterial(0.42f, 0.26f, 0.10f, 0.15f, 12.0f);
    drawCylinder(cx, cy - 0.25f, cz, 0.009f, 0.009f, 0.25f, 6);
    setMaterial(0.55f, 0.35f, 0.18f, 0.15f, 14.0f);
    drawCylinder(cx, cy - 0.25f, cz, 0.072f, 0.088f, 0.085f, 12);
    drawDisk(cx, cy - 0.25f, cz, 0.072f, 12);
    setMaterial(0.22f, 0.58f, 0.22f, 0.05f, 8.0f);
    glPushMatrix();
      glTranslatef(cx, cy - 0.19f, cz);
      glutSolidSphere(0.105f, 10, 10);
    glPopMatrix();
    setMaterial(0.18f, 0.50f, 0.18f, 0.05f, 6.0f);
    for(int i=0;i<4;i++){
        float a = i * (float)M_PI * 0.5f + 0.3f;
        glPushMatrix();
          glTranslatef(cx + 0.10f*cosf(a), cy - 0.22f - i*0.06f, cz + 0.10f*sinf(a));
          glScalef(0.12f, 0.035f, 0.05f);
          glutSolidSphere(1.0f, 7, 5);
        glPopMatrix();
    }
}

static void drawTallPot(float cx, float cz, float h)
{
    setMaterial(0.48f, 0.30f, 0.14f, 0.12f, 14.0f);
    drawCylinder(cx, 0.0f, cz, 0.22f, 0.28f, 0.34f, 16);
    setMaterial(0.38f, 0.24f, 0.10f, 0.08f, 8.0f);
    drawDisk(cx, 0.34f, cz, 0.28f, 16);
    setMaterial(0.30f, 0.20f, 0.10f, 0.08f, 8.0f);
    drawCylinder(cx, 0.34f, cz, 0.048f, 0.030f, h*0.52f, 8);
    setMaterial(0.28f, 0.18f, 0.08f, 0.08f, 6.0f);
    drawCylinder(cx-0.05f, 0.34f+h*0.35f, cz, 0.028f, 0.016f, h*0.20f, 6);
    drawCylinder(cx+0.05f, 0.34f+h*0.38f, cz+0.04f, 0.026f, 0.014f, h*0.17f, 6);
    float fc[][3]={
        {cx,       h*0.55f, cz      },
        {cx-0.16f, h*0.60f, cz+0.09f},
        {cx+0.12f, h*0.65f, cz-0.07f},
        {cx-0.07f, h*0.68f, cz-0.11f},
        {cx+0.18f, h*0.57f, cz+0.12f},
    };
    float fr[] = {0.28f, 0.19f, 0.17f, 0.16f, 0.17f};
    for(int i=0;i<5;i++){
        setMaterial(0.18f+i*0.02f, 0.52f+i*0.02f, 0.18f, 0.05f, 6.0f);
        glPushMatrix();
          glTranslatef(fc[i][0], 0.34f+fc[i][1], fc[i][2]);
          glutSolidSphere(fr[i], 10, 10);
        glPopMatrix();
    }
}

static void drawWallArt(float x, float y, float z,
                        float w, float h, float depth,
                        float nr, float ng, float nb,
                        float cr, float cg, float cb)
{
    setMaterial(0.18f, 0.13f, 0.08f, 0.35f, 36.0f);
    float fw = 0.048f;
    drawBox(x-fw, y-fw, z-0.015f, fw, h+fw*2, depth);
    drawBox(x+w,  y-fw, z-0.015f, fw, h+fw*2, depth);
    drawBox(x-fw, y-fw, z-0.015f, w+fw*2, fw,  depth);
    drawBox(x-fw, y+h,  z-0.015f, w+fw*2, fw,  depth);
    setMaterial(cr, cg, cb, 0.05f, 4.0f);
    glBegin(GL_QUADS);
      glNormal3f(nr, ng, nb);
      glVertex3f(x,   y,   z); glVertex3f(x+w, y,   z);
      glVertex3f(x+w, y+h, z); glVertex3f(x,   y+h, z);
    glEnd();
    setMaterial(cr*0.55f, cg*0.60f, cb*0.50f, 0.08f, 6.0f);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);
    glBegin(GL_QUADS);
      glNormal3f(nr, ng, nb);
      glVertex3f(x+w*0.15f, y+h*0.25f, z+0.003f);
      glVertex3f(x+w*0.55f, y+h*0.25f, z+0.003f);
      glVertex3f(x+w*0.45f, y+h*0.70f, z+0.003f);
      glVertex3f(x+w*0.10f, y+h*0.70f, z+0.003f);
    glEnd();
    glDisable(GL_POLYGON_OFFSET_FILL);
}

void drawCornerDecor()
{
    float hw = ROOM_W * 0.5f;
    float hd = ROOM_D * 0.5f;
    float rx0 = PC_X1;
    float rx1 = hw;

    drawTallPot(rx1 - 0.9f, hd - 1.4f, 1.5f);
    drawCornerShelf(rx1 - 0.07f, hd - 4.2f, -90.0f);

    drawTallPot(rx0 + 0.7f, hd - 1.6f, 1.4f);

    drawTallPot(rx1 - 0.9f, -hd + 1.4f, 1.7f);
    drawCornerShelf(rx1 - 1.2f, -hd + 0.07f, 0.0f);

    drawTallPot(rx0 + 0.7f, -hd + 1.4f, 1.5f);
    drawCornerShelf(rx0 + 1.2f, -hd + 0.07f, 0.0f);

    drawHangingPlant(3.0f, ROOM_H - 0.28f, hd - 0.12f);
    drawHangingPlant(7.0f, ROOM_H - 0.28f, hd - 0.12f);
}

void drawPlants()
{
    float hw = ROOM_W * 0.5f;
    drawPottedPlant(hw - 0.85f,  2.0f, 0.85f);
    drawPottedPlant(hw - 0.85f, -2.0f, 0.95f);
    drawPottedPlant(PC_X1 + 1.0f, -4.2f, 0.80f);
}

void drawPaintings()
{
    float hw = ROOM_W * 0.5f, hd = ROOM_D * 0.5f;

    drawWallArt( 1.0f, 1.3f, -hd+0.04f, 1.0f, 0.85f, 0.04f, 0,0,1, 0.88f,0.65f,0.35f);
    drawWallArt( 4.2f, 1.3f, -hd+0.04f, 0.85f,0.75f, 0.04f, 0,0,1, 0.40f,0.55f,0.78f);

    drawWallArt(hw-0.04f, 1.3f,  0.6f, 0.04f, 0.95f, 1.0f, -1,0,0, 0.82f,0.58f,0.32f);
    drawWallArt(hw-0.04f, 1.3f, -2.6f, 0.04f, 0.85f, 0.90f,-1,0,0, 0.42f,0.28f,0.62f);

    setMaterial(0.10f, 0.08f, 0.06f, 0.3f, 24.0f);
    drawBox(6.5f, 2.4f, -hd+0.14f, 1.0f, 0.40f, 0.09f);
    setMaterial(0.92f, 0.55f, 0.12f, 0.5f, 48.0f);
    drawBox(6.6f, 2.45f, -hd+0.18f, 0.80f, 0.30f, 0.035f);
}

void drawVIPBox()
{
    drawLongBenchTable(5.5f, -4.8f, 2.5f, 0.75f);
}

void drawSeatingArea()
{
    drawModernTableSet(2.8f,  3.5f);
    drawModernTableSet(5.5f,  3.5f);
    drawModernTableSet(2.0f, -3.5f);
    drawModernTableSet(5.0f, -3.5f);

    drawRoundTableSet(8.2f,  2.0f);
    drawCoffeeCup(8.2f, 0.78f,  2.0f);

    drawRoundTableSet(8.2f, -2.0f);
    drawCoffeeCup(8.2f, 0.78f, -2.0f);
}

void drawPrepSeatingArea()
{
    float cx = PC_X0 + PC_W * 0.55f;
    drawRoundTableSet(cx, -3.5f);
    drawCoffeeCup(cx, 0.78f, -3.5f);
    drawRoundTableSet(cx,  0.0f);
    drawCoffeeCup(cx, 0.78f,  0.0f);
    drawRoundTableSet(cx,  3.5f);
    drawCoffeeCup(cx, 0.78f,  3.5f);
}

void drawLongBenchTable(float cx, float cz, float w, float d)
{
    setMaterial(0.30f, 0.19f, 0.08f, 0.2f, 28.0f);
    float hpx[]={cx-w*0.5f+0.10f, cx+w*0.5f-0.10f, cx-w*0.5f+0.10f, cx+w*0.5f-0.10f};
    float hpz[]={cz-d*0.5f+0.07f, cz-d*0.5f+0.07f, cz+d*0.5f-0.07f, cz+d*0.5f-0.07f};
    for(int i=0;i<4;i++)
        drawCylinder(hpx[i], 0.0f, hpz[i], 0.026f, 0.026f, 0.73f, 10);

    setMaterial(0.55f, 0.36f, 0.15f, 0.28f, 38.0f);
    drawBox(cx-w*0.5f, 0.73f, cz-d*0.5f, w, 0.052f, d);
    setMaterial(0.68f, 0.48f, 0.20f, 0.36f, 50.0f);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-1.0f, -1.0f);
    glBegin(GL_QUADS);
      glNormal3f(0,1,0);
      glVertex3f(cx-w*0.5f+0.008f, 0.782f, cz-d*0.5f+0.008f);
      glVertex3f(cx+w*0.5f-0.008f, 0.782f, cz-d*0.5f+0.008f);
      glVertex3f(cx+w*0.5f-0.008f, 0.782f, cz+d*0.5f-0.008f);
      glVertex3f(cx-w*0.5f+0.008f, 0.782f, cz+d*0.5f-0.008f);
    glEnd();
    glDisable(GL_POLYGON_OFFSET_FILL);

    int nC = (int)(w / 1.05f);
    if(nC < 2) nC = 2;
    for(int i=0;i<nC;i++){
        float gx = cx - w*0.5f + (i+0.5f)*(w/nC);
        drawChair(gx, cz + d*0.5f + 0.95f, 180.0f);
        drawChair(gx, cz - d*0.5f - 0.95f,   0.0f);
    }
    drawChair(cx - w*0.5f - 0.95f, cz,  90.0f);
    drawChair(cx + w*0.5f + 0.95f, cz, 270.0f);

    drawCoffeeCup(cx - w*0.20f, 0.782f, cz);
    drawCoffeeCup(cx + w*0.20f, 0.782f, cz);
}

void drawSquareTable4(float cx, float cz)
{
    float sz = 0.80f, cao = 0.72f;
    setMaterial(0.18f, 0.17f, 0.18f, 0.6f, 64.0f);
    float lx[] = {-sz*0.5f+0.07f,  sz*0.5f-0.07f, -sz*0.5f+0.07f,  sz*0.5f-0.07f};
    float lz[] = {-sz*0.5f+0.07f, -sz*0.5f+0.07f,  sz*0.5f-0.07f,  sz*0.5f-0.07f};
    for(int i=0;i<4;i++)
        drawCylinder(cx+lx[i], 0.0f, cz+lz[i], 0.020f, 0.020f, cao, 8);

    setMaterial(0.55f, 0.34f, 0.14f, 0.30f, 40.0f);
    drawBox(cx-sz*0.5f, cao, cz-sz*0.5f, sz, 0.046f, sz);
    setMaterial(0.68f, 0.46f, 0.20f, 0.38f, 52.0f);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-1.0f, -1.0f);
    glBegin(GL_QUADS);
      glNormal3f(0,1,0);
      glVertex3f(cx-sz*0.5f+0.005f, cao+0.046f, cz-sz*0.5f+0.005f);
      glVertex3f(cx+sz*0.5f-0.005f, cao+0.046f, cz-sz*0.5f+0.005f);
      glVertex3f(cx+sz*0.5f-0.005f, cao+0.046f, cz+sz*0.5f-0.005f);
      glVertex3f(cx-sz*0.5f+0.005f, cao+0.046f, cz+sz*0.5f-0.005f);
    glEnd();
    glDisable(GL_POLYGON_OFFSET_FILL);

    float dist = sz*0.5f + 1.05f;
    drawChair(cx,      cz-dist,   0.0f);
    drawChair(cx,      cz+dist, 180.0f);
    drawChair(cx-dist, cz,        90.0f);
    drawChair(cx+dist, cz,       270.0f);
}

void drawRockGarden(float cx, float cz, float scale)
{
    glPushMatrix();
    glTranslatef(cx, 0.0f, cz);
    glScalef(scale, scale, scale);

    setMaterial(0.38f, 0.36f, 0.34f, 0.35f, 40.0f);
    drawBox(-0.72f, 0.0f, -0.44f, 1.44f, 0.10f, 0.88f);
    setMaterial(0.46f, 0.44f, 0.42f, 0.45f, 56.0f);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-1.0f, -1.0f);
    glBegin(GL_QUADS);
      glNormal3f(0,1,0);
      glVertex3f(-0.70f, 0.10f, -0.42f); glVertex3f( 0.70f, 0.10f, -0.42f);
      glVertex3f( 0.70f, 0.10f,  0.42f); glVertex3f(-0.70f, 0.10f,  0.42f);
    glEnd();
    glDisable(GL_POLYGON_OFFSET_FILL);

    setMaterial(0.86f, 0.82f, 0.70f, 0.08f, 8.0f);
    drawBox(-0.68f, 0.10f, -0.40f, 1.36f, 0.015f, 0.80f);

    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);
    setMaterial(0.76f, 0.72f, 0.60f, 0.05f, 4.0f);
    for(int i=0;i<6;i++){
        float rz = -0.35f + i*(0.70f/5.0f);
        drawBox(-0.66f, 0.116f, rz, 1.32f, 0.005f, 0.018f);
    }
    glDisable(GL_POLYGON_OFFSET_FILL);

    setMaterial(0.32f, 0.30f, 0.28f, 0.4f, 48.0f);
    glPushMatrix();
      glTranslatef(-0.08f, 0.115f, -0.04f);
      glScalef(0.20f, 0.34f, 0.16f);
      glutSolidSphere(1.0f, 14, 14);
    glPopMatrix();
    setMaterial(0.44f, 0.42f, 0.40f, 0.5f, 64.0f);
    glPushMatrix();
      glTranslatef(-0.06f, 0.115f+0.34f*0.52f, -0.03f);
      glScalef(0.09f, 0.12f, 0.07f);
      glutSolidSphere(1.0f, 10, 10);
    glPopMatrix();

    setMaterial(0.40f, 0.38f, 0.36f, 0.38f, 44.0f);
    glPushMatrix();
      glTranslatef(0.26f, 0.115f, 0.10f);
      glScalef(0.12f, 0.18f, 0.10f);
      glutSolidSphere(1.0f, 10, 10);
    glPopMatrix();

    setMaterial(0.36f, 0.34f, 0.32f, 0.35f, 40.0f);
    glPushMatrix();
      glTranslatef(0.36f, 0.115f, -0.16f);
      glScalef(0.09f, 0.12f, 0.08f);
      glutSolidSphere(1.0f, 8, 8);
    glPopMatrix();

    setMaterial(0.50f, 0.48f, 0.46f, 0.40f, 48.0f);
    glPushMatrix();
      glTranslatef(-0.38f, 0.115f, 0.13f);
      glScalef(0.16f, 0.052f, 0.12f);
      glutSolidSphere(1.0f, 8, 6);
    glPopMatrix();
    glPushMatrix();
      glTranslatef(-0.44f, 0.115f, -0.20f);
      glScalef(0.12f, 0.044f, 0.09f);
      glutSolidSphere(1.0f, 8, 6);
    glPopMatrix();

    setMaterial(0.52f, 0.31f, 0.12f, 0.15f, 16.0f);
    drawCylinder(-0.46f, 0.115f, 0.04f, 0.054f, 0.066f, 0.058f, 12);
    setMaterial(0.28f, 0.18f, 0.08f, 0.1f, 8.0f);
    drawCylinder(-0.46f, 0.173f, 0.04f, 0.016f, 0.009f, 0.16f, 8);
    setMaterial(0.20f, 0.55f, 0.20f, 0.05f, 6.0f);
    glPushMatrix();
      glTranslatef(-0.46f, 0.345f, 0.04f);
      glScalef(1.0f, 0.62f, 1.0f);
      glutSolidSphere(0.085f, 10, 10);
    glPopMatrix();
    setMaterial(0.16f, 0.48f, 0.16f, 0.05f, 6.0f);
    glPushMatrix();
      glTranslatef(-0.41f, 0.318f, 0.11f);
      glScalef(1.0f, 0.55f, 1.0f);
      glutSolidSphere(0.058f, 8, 8);
    glPopMatrix();

    setMaterial(0.42f, 0.40f, 0.38f, 0.3f, 32.0f);
    drawCylinder(0.46f, 0.115f, 0.04f, 0.034f, 0.034f, 0.020f, 8);
    drawCylinder(0.46f, 0.135f, 0.04f, 0.015f, 0.015f, 0.090f, 6);
    drawBox(0.46f-0.048f, 0.225f, 0.04f-0.048f, 0.096f, 0.024f, 0.096f);
    drawBox(0.46f-0.032f, 0.212f, 0.04f-0.032f, 0.064f, 0.014f, 0.064f);
    setEmissiveMaterial(1.0f, 0.85f, 0.45f, 0.55f, 0.45f, 0.18f);
    glPushMatrix();
      glTranslatef(0.46f, 0.222f, 0.04f);
      glutSolidSphere(0.018f, 7, 7);
    glPopMatrix();
    {GLfloat noem[]={0,0,0,1}; glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noem);}

    glPopMatrix();
}

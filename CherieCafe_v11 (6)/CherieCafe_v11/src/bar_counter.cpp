// ============================================================
//  bar_counter.cpp  –  Bar counter, prep room, kitchen equipment
// ============================================================

#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <cmath>

#include "../include/primitives.h"
#include "../include/config.h"
#include "../include/bar_counter.h"

// ============================================================
//  drawServiceCounter  –  Front serving counter
// ============================================================
void drawServiceCounter()
{
    float hw = ROOM_W*0.5f, hd = ROOM_D*0.5f;

    setMaterial(0.35f, 0.22f, 0.10f, 0.1f, 16.0f);
    drawBox(-hw+0.2f, 0.0f, -hd+0.2f, 5.0f, 1.05f, 1.30f);
    setMaterial(0.70f, 0.50f, 0.28f, 0.5f, 64.0f);
    drawBox(-hw+0.2f, 1.05f, -hd+0.2f, 5.0f, 0.07f, 1.35f);

    setMaterial(0.35f, 0.22f, 0.10f, 0.1f, 16.0f);
    drawBox(-hw+0.2f, 0.0f, -hd+0.2f, 1.50f, 1.05f, 4.5f);
    setMaterial(0.70f, 0.50f, 0.28f, 0.5f, 64.0f);
    drawBox(-hw+0.2f, 1.05f, -hd+0.2f, 1.55f, 0.07f, 4.5f);

    // Espresso machine
    setMaterial(0.22f, 0.22f, 0.24f, 0.8f, 96.0f);
    drawBox(-hw+0.5f, 1.12f, -hd+0.4f, 0.65f, 0.60f, 0.65f);
    drawCylinder(-hw+0.72f, 1.72f, -hd+0.70f, 0.04f, 0.04f, 0.25f, 8);
    drawCylinder(-hw+0.72f, 1.72f, -hd+0.72f, 0.08f, 0.08f, 0.05f, 16);

    setMaterial(0.65f, 0.65f, 0.68f, 0.8f, 80.0f);
    glPushMatrix();
      glTranslatef(-hw+0.88f, 1.78f, -hd+0.72f);
      glutSolidSphere(0.13f, 14, 14);
    glPopMatrix();

    setMaterial(0.28f, 0.20f, 0.12f, 0.2f, 24.0f);
    drawBox(-hw+1.6f, 0.0f, -hd+0.25f, 3.2f, 1.05f, 1.10f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    GLfloat kg[] = {0.6f,0.85f,0.90f,0.22f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, kg);
    glColor4f(0.6f,0.85f,0.90f,0.22f);
    drawBox(-hw+1.65f, 0.05f, -hd+1.38f, 3.10f, 0.95f, 0.04f);
    glDisable(GL_BLEND);

    setMaterial(0.75f, 0.60f, 0.40f, 0.1f, 8.0f);
    for(int i=0;i<2;i++){
        drawBox(-hw+1.8f+i*1.4f, 0.35f, -hd+0.30f, 1.20f, 0.04f, 1.00f);
        drawBox(-hw+1.8f+i*1.4f, 0.70f, -hd+0.30f, 1.20f, 0.04f, 1.00f);
    }
    setMaterial(0.90f, 0.72f, 0.50f, 0.1f, 8.0f);
    for(int i=0;i<4;i++)
        drawDisk(-hw+2.0f+i*0.85f, 1.14f, -hd+0.80f, 0.16f);

    setMaterial(0.10f, 0.10f, 0.12f, 0.5f, 48.0f);
    drawBox(-hw+4.6f, 1.12f, -hd+0.35f, 0.55f, 0.40f, 0.08f);
    setMaterial(0.18f, 0.45f, 0.72f, 0.2f, 16.0f);
    drawBox(-hw+4.65f, 1.16f, -hd+0.34f, 0.45f, 0.30f, 0.02f);
}

// ============================================================
//  drawCakeShelf  –  Pastry display shelf
// ============================================================
void drawCakeShelf(bool rightSide)
{
    float hw = ROOM_W*0.5f;
    float x0 = rightSide ? (hw-1.25f) : (-hw+0.05f);
    float sign = rightSide ? 1.0f : -1.0f;

    setMaterial(0.28f, 0.18f, 0.08f, 0.1f, 12.0f);
    drawBox(x0, 0.0f, -5.5f, sign*1.20f, 3.8f, 11.0f);

    setMaterial(0.50f, 0.32f, 0.15f, 0.15f, 16.0f);
    for(int i=0;i<5;i++){
        float ky = 0.30f+i*0.65f;
        drawBox(x0, ky, -5.5f, sign*1.20f, 0.04f, 11.0f);
    }

    float colors[][3] = {
        {0.85f,0.62f,0.30f},{0.75f,0.45f,0.20f},
        {0.90f,0.80f,0.60f},{0.65f,0.35f,0.18f},
        {0.80f,0.70f,0.50f},{0.70f,0.50f,0.25f}
    };
    for(int tang=0;tang<6;tang++){
        float ky=0.35f+tang*0.65f;
        setMaterial(colors[tang][0],colors[tang][1],colors[tang][2],0.1f,8.0f);
        for(int j=0;j<8;j++){
            float jz=-7.5f+j*1.8f;
            drawBox(x0+sign*0.05f, ky+0.05f, jz, sign*0.80f, 0.25f, 1.40f);
        }
    }
}

// ============================================================
//  drawKitchenArea  –  Behind-counter kitchen
// ============================================================
void drawKitchenArea()
{
    float hw = ROOM_W*0.5f, hd = ROOM_D*0.5f;

    setMaterial(0.72f, 0.68f, 0.64f, 0.05f, 8.0f);
    drawBox(-hw+0.2f, 0.0f, -hd+3.0f, 0.18f, ROOM_H, 6.0f);
    drawBox(-hw+0.2f, 0.0f, -hd+0.2f, 7.5f, ROOM_H, 0.18f);

    setMaterial(0.70f, 0.70f, 0.72f, 0.6f, 64.0f);
    glPushMatrix();
      glTranslatef(-hw+2.2f, 1.0f, -hd+2.5f);
      glScalef(1.0f, 0.8f, 1.0f);
      glutSolidSphere(0.45f, 16, 16);
    glPopMatrix();
    setMaterial(0.40f, 0.40f, 0.42f, 0.5f, 48.0f);
    drawCylinder(-hw+2.2f, 0.8f, -hd+2.5f, 0.06f, 0.06f, 0.6f, 10);

    setMaterial(0.30f, 0.30f, 0.32f, 0.4f, 40.0f);
    drawBox(-hw+3.5f, 0.60f, -hd+0.4f, 1.40f, 0.55f, 1.20f);
    drawBox(-hw+5.2f, 0.60f, -hd+0.4f, 1.40f, 0.55f, 1.20f);
    setMaterial(0.12f, 0.12f, 0.14f, 0.7f, 80.0f);
    drawBox(-hw+3.55f, 0.65f, -hd+1.58f, 1.30f, 0.45f, 0.04f);
    drawBox(-hw+5.25f, 0.65f, -hd+1.58f, 1.30f, 0.45f, 0.04f);

    setMaterial(0.78f, 0.78f, 0.80f, 0.7f, 80.0f);
    drawBox(-hw+0.5f, 0.90f, -hd+0.4f, 7.2f, 0.04f, 1.35f);
    setMaterial(0.65f, 0.65f, 0.67f, 0.5f, 48.0f);
    float chanBepX[] = {-hw+0.6f, -hw+3.5f, -hw+7.0f};
    for(float bx : chanBepX){
        drawCylinder(bx, 0.0f, -hd+0.5f,  0.03f, 0.03f, 0.90f, 8);
        drawCylinder(bx, 0.0f, -hd+1.65f, 0.03f, 0.03f, 0.90f, 8);
    }
}

// ============================================================
//  drawModernBarCounter  –  Full barista counter on +X wall
// ============================================================
void drawModernBarCounter()
{
    float hw = ROOM_W * 0.5f;

    // Counter body – dark wood
    setMaterial(0.22f, 0.14f, 0.07f, 0.18f, 24.0f);
    drawBox(hw-1.58f, 0.0f, -4.0f, 1.40f, 1.08f, 8.0f);

    // Wood grain panels
    setMaterial(0.18f, 0.11f, 0.05f, 0.1f, 12.0f);
    for(int i=0;i<5;i++){
        float gz=-3.8f+i*1.50f;
        drawBox(hw-1.57f, 0.08f, gz, 1.38f, 0.92f, 0.025f);
    }

    // Stone counter top
    setMaterial(0.58f, 0.58f, 0.60f, 0.75f, 96.0f);
    drawBox(hw-1.65f, 1.08f, -4.05f, 1.52f, 0.06f, 8.1f);

    // Inox counter edge
    setMaterial(0.72f, 0.72f, 0.74f, 0.85f, 128.0f);
    drawBox(hw-1.66f, 1.13f, -4.06f, 0.025f, 0.025f, 8.12f);
    drawBox(hw-0.14f, 1.13f, -4.06f, 0.025f, 0.025f, 8.12f);
    drawBox(hw-1.66f, 1.13f, -4.06f, 1.54f, 0.025f, 0.025f);
    drawBox(hw-1.66f, 1.13f,  3.96f, 1.54f, 0.025f, 0.025f);

    // Back shelf – dark wood
    setMaterial(0.18f, 0.11f, 0.05f, 0.12f, 16.0f);
    drawBox(hw-0.30f, 0.0f, -4.0f, 0.28f, 3.80f, 8.0f);

    // 5 shelf boards
    setMaterial(0.32f, 0.20f, 0.10f, 0.2f, 20.0f);
    float tangY[] = {0.45f, 1.20f, 1.85f, 2.50f, 3.15f};
    for(int i=0;i<5;i++)
        drawBox(hw-0.29f, tangY[i], -4.0f, 0.26f, 0.04f, 8.0f);

    // Ingredient jars (glass)
    struct JarItem { float z; float cr,cg,cb; float tr,tg,tb; } jars[] = {
        {-4.4f, 0.28f,0.16f,0.06f, 0.75f,0.88f,0.85f},
        {-2.5f, 0.22f,0.50f,0.18f, 0.75f,0.88f,0.85f},
        {-1.5f, 0.88f,0.20f,0.30f, 0.82f,0.70f,0.72f},
        {-0.4f, 0.90f,0.55f,0.12f, 0.88f,0.80f,0.68f},
        { 0.8f, 0.35f,0.20f,0.08f, 0.78f,0.72f,0.66f},
        { 2.1f, 0.95f,0.93f,0.88f, 0.80f,0.88f,0.88f},
        { 3.4f, 0.96f,0.94f,0.88f, 0.80f,0.85f,0.80f},
    };
    for(auto& j : jars){
        float lx=hw-0.22f, ly=tangY[2]+0.05f;
        setMaterial(j.cr,j.cg,j.cb, 0.05f, 8.0f);
        drawCylinder(lx, ly, j.z, 0.058f, 0.058f, 0.18f, 14);
        glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        {
            GLfloat d[]={j.tr,j.tg,j.tb,0.30f};
            GLfloat s[]={0.90f,0.90f,0.90f,1.0f};
            glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,  d);
            glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, s);
            glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 96.0f);
            GLfloat em[]={0,0,0,1}; glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, em);
            glColor4f(j.tr,j.tg,j.tb,0.30f);
            drawCylinder(lx, ly, j.z, 0.065f, 0.065f, 0.22f, 18);
        }
        glDepthMask(GL_TRUE); glDisable(GL_BLEND);
        setMaterial(0.68f,0.68f,0.70f, 0.7f, 64.0f);
        drawCylinder(lx, ly+0.22f, j.z, 0.035f, 0.035f, 0.06f, 12);
        drawDisk(lx, ly+0.22f, j.z, 0.065f, 12);
    }

    // Espresso machine
    float mx=hw-1.35f, mz=-2.8f;
    setMaterial(0.25f,0.25f,0.27f, 0.85f, 120.0f);
    drawBox(mx-0.22f, 1.14f, mz-0.24f, 0.44f, 0.52f, 0.48f);
    setMaterial(0.35f,0.35f,0.37f, 0.9f, 128.0f);
    drawBox(mx-0.21f, 1.14f, mz+0.24f, 0.42f, 0.50f, 0.025f);
    setMaterial(0.08f,0.08f,0.10f, 0.5f, 48.0f);
    drawBox(mx-0.08f, 1.42f, mz+0.266f, 0.16f, 0.08f, 0.02f);
    setMaterial(0.55f,0.55f,0.57f, 0.8f, 96.0f);
    drawCylinder(mx-0.10f, 1.14f, mz+0.15f, 0.040f, 0.040f, 0.18f, 10);
    drawCylinder(mx+0.05f, 1.14f, mz+0.15f, 0.040f, 0.040f, 0.18f, 10);
    drawDisk(mx-0.10f, 1.14f, mz+0.15f, 0.052f, 10);
    drawDisk(mx+0.05f, 1.14f, mz+0.15f, 0.052f, 10);
    setMaterial(0.60f,0.60f,0.62f, 0.75f, 80.0f);
    drawBox(mx-0.23f, 1.14f, mz-0.25f, 0.46f, 0.04f, 0.22f);

    // Bean hopper (glass)
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    {
        GLfloat d[]={0.78f,0.88f,0.86f,0.35f};
        GLfloat s[]={0.9f,0.9f,0.9f,1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,  d);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, s);
        glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 112.0f);
        GLfloat em[]={0,0,0,1}; glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, em);
        glColor4f(0.78f,0.88f,0.86f,0.35f);
        drawCylinder(mx, 1.66f, mz, 0.095f, 0.085f, 0.30f, 16);
    }
    glDepthMask(GL_TRUE); glDisable(GL_BLEND);
    setMaterial(0.22f,0.13f,0.05f, 0.05f, 8.0f);
    drawCylinder(mx, 1.68f, mz, 0.072f, 0.072f, 0.22f, 14);
    setMaterial(0.55f,0.55f,0.57f, 0.7f, 64.0f);
    drawCylinder(mx, 1.96f, mz, 0.045f, 0.045f, 0.08f, 12);

    // Glass cups (3 stacks)
    for(int stack=0;stack<3;stack++){
        float gz=-1.5f+stack*0.85f;
        for(int ci=0;ci<3;ci++){
            float cy0=tangY[1]+0.05f+ci*0.10f;
            glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glDepthMask(GL_FALSE);
            {
                GLfloat d[]={0.85f,0.92f,0.92f,0.25f};
                GLfloat s[]={1.0f,1.0f,1.0f,1.0f};
                glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,  d);
                glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, s);
                glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 128.0f);
                GLfloat em[]={0,0,0,1}; glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, em);
                glColor4f(0.85f,0.92f,0.92f,0.25f);
                drawCylinder(hw-0.20f, cy0, gz, 0.038f, 0.048f, 0.09f, 14);
            }
            glDepthMask(GL_TRUE); glDisable(GL_BLEND);
            setMaterial(0.80f,0.88f,0.88f, 0.6f, 64.0f);
            drawDisk(hw-0.20f, cy0, gz, 0.038f, 12);
        }
    }

    // Shaker
    float sx=hw-1.30f, sz=1.8f;
    setMaterial(0.72f,0.72f,0.74f, 0.85f, 112.0f);
    drawCylinder(sx, tangY[1]+0.05f, sz, 0.055f, 0.045f, 0.22f, 16);
    drawDisk(sx, tangY[1]+0.05f, sz, 0.055f, 14);
    drawCylinder(sx, tangY[1]+0.27f, sz, 0.045f, 0.035f, 0.08f, 14);
    setMaterial(0.62f,0.62f,0.64f, 0.8f, 96.0f);
    drawCylinder(sx, tangY[1]+0.35f, sz, 0.038f, 0.038f, 0.05f, 12);
    drawDisk(sx, tangY[1]+0.40f, sz, 0.038f, 12);

    // Hanging glass rack
    float keTreoY=3.70f;
    setMaterial(0.55f,0.55f,0.57f, 0.7f, 64.0f);
    drawBox(hw-0.28f, keTreoY, -3.8f, 0.22f, 0.025f, 7.6f);
    for(int i=0;i<5;i++){
        float gz=-4.0f+i*1.8f;
        drawBox(hw-0.28f, keTreoY-0.20f, gz, 0.22f, 0.025f, 0.025f);
        for(int jj=0;jj<3;jj++){
            float gz2=gz+jj*0.55f;
            setMaterial(0.50f,0.50f,0.52f, 0.6f, 48.0f);
            drawCylinder(hw-0.18f, keTreoY-0.35f, gz2, 0.008f, 0.008f, 0.16f, 6);
            glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glDepthMask(GL_FALSE);
            {
                GLfloat d[]={0.82f,0.90f,0.90f,0.22f};
                GLfloat s[]={1.0f,1.0f,1.0f,1.0f};
                glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,  d);
                glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, s);
                glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 128.0f);
                GLfloat em[]={0,0,0,1}; glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, em);
                glColor4f(0.82f,0.90f,0.90f,0.22f);
                drawCylinder(hw-0.18f, keTreoY-0.35f-0.14f, gz2, 0.048f, 0.036f, 0.14f, 14);
            }
            glDepthMask(GL_TRUE); glDisable(GL_BLEND);
            setMaterial(0.55f,0.55f,0.57f, 0.6f, 48.0f);
        }
    }

    // Prep area spotlight (GL_LIGHT6)
    {
        GLenum lid=GL_LIGHT6;
        GLfloat pos[]  ={hw-0.90f, ROOM_H-0.30f, -0.5f, 1.0f};
        GLfloat diff[] ={1.0f, 0.85f, 0.50f, 1.0f};
        GLfloat spec[] ={0.6f, 0.50f, 0.30f, 1.0f};
        GLfloat amb[]  ={0.04f, 0.03f, 0.02f, 1.0f};
        GLfloat sd[]   ={0.0f, -1.0f, 0.0f};
        glLightfv(lid, GL_POSITION,       pos);
        glLightfv(lid, GL_DIFFUSE,        diff);
        glLightfv(lid, GL_SPECULAR,       spec);
        glLightfv(lid, GL_AMBIENT,        amb);
        glLightfv(lid, GL_SPOT_DIRECTION, sd);
        glLightf (lid, GL_SPOT_CUTOFF,    45.0f);
        glLightf (lid, GL_SPOT_EXPONENT,   6.0f);
        glLightf (lid, GL_CONSTANT_ATTENUATION,  0.4f);
        glLightf (lid, GL_LINEAR_ATTENUATION,    0.08f);
        glLightf (lid, GL_QUADRATIC_ATTENUATION, 0.01f);
        glEnable(lid);
    }
}

// ============================================================
//  drawPrepRoom  –  Full prep/barista room
// ============================================================
void drawPrepRoom()
{
    // --- Floor ---
    {
        GLfloat d[]  ={0.52f,0.32f,0.16f,1.0f};
        GLfloat s[]  ={0.12f,0.10f,0.08f,1.0f};
        GLfloat a[]  ={0.08f,0.05f,0.02f,1.0f};
        GLfloat em[] ={0.0f,0.0f,0.0f,1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,   d);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR,  s);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,   a);
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION,  em);
        glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 16.0f);
        glColor3f(0.52f,0.32f,0.16f);
        glBegin(GL_QUADS);
          glNormal3f(0.0f,1.0f,0.0f);
          glVertex3f(PC_X0,0.0f,PC_Z0);
          glVertex3f(PC_X1,0.0f,PC_Z0);
          glVertex3f(PC_X1,0.0f,PC_Z1);
          glVertex3f(PC_X0,0.0f,PC_Z1);
        glEnd();
        glEnable(GL_POLYGON_OFFSET_FILL);
        glPolygonOffset(2.0f,2.0f);
        GLfloat dv[]={0.42f,0.25f,0.11f,1.0f};
        GLfloat sv[]={0.06f,0.05f,0.04f,1.0f};
        GLfloat av[]={0.06f,0.04f,0.02f,1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,  dv);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, sv);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,  av);
        glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 8.0f);
        glColor3f(0.42f,0.25f,0.11f);
        int nVanPC=18; float vanW=0.025f, stepV=PC_D/nVanPC;
        for(int i=1;i<nVanPC;i++){
            float zv=PC_Z0+i*stepV;
            glBegin(GL_QUADS);
              glNormal3f(0.0f,1.0f,0.0f);
              glVertex3f(PC_X0,0.0f,zv);
              glVertex3f(PC_X1,0.0f,zv);
              glVertex3f(PC_X1,0.0f,zv+vanW);
              glVertex3f(PC_X0,0.0f,zv+vanW);
            glEnd();
        }
        glDisable(GL_POLYGON_OFFSET_FILL);
    }

    // --- Ceiling beams (prep room section) ---
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f,1.0f);
    {
        GLfloat d[]  ={0.85f,0.84f,0.82f,1.0f};
        GLfloat s[]  ={0.0f,0.0f,0.0f,1.0f};
        GLfloat a[]  ={0.14f,0.13f,0.12f,1.0f};
        GLfloat em[] ={0.0f,0.0f,0.0f,1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,   d);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR,  s);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,   a);
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION,  em);
        glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 0.0f);
        glColor3f(0.85f,0.84f,0.82f);
        for(int i=0;i<=4;i++){
            float xd=PC_X0+i*(PC_W/4);
            drawBox(xd-0.08f, PC_H-0.18f, PC_Z0, 0.16f, 0.18f, PC_D);
        }
    }
    glDisable(GL_POLYGON_OFFSET_FILL);

    // --- Outer wall (PC_X0) ---
    setMaterial(0.78f,0.65f,0.52f, 0.05f, 8.0f);
    glBegin(GL_QUADS);
      glNormal3f(1,0,0);
      glVertex3f(PC_X0,0,PC_Z0); glVertex3f(PC_X0,0,PC_Z1);
      glVertex3f(PC_X0,PC_H,PC_Z1); glVertex3f(PC_X0,PC_H,PC_Z0);
    glEnd();
    setMaterial(0.60f,0.50f,0.40f, 0.03f, 4.0f);
    for(int i=0;i<10;i++){
        float gy=i*0.28f;
        drawBox(PC_X0, gy, PC_Z0, 0.02f, 0.02f, PC_D);
    }

    // --- Back wall (PC_Z0) ---
    setMaterial(0.78f,0.65f,0.52f, 0.05f, 8.0f);
    glBegin(GL_QUADS);
      glNormal3f(0,0,1);
      glVertex3f(PC_X0,0,PC_Z0); glVertex3f(PC_X1,0,PC_Z0);
      glVertex3f(PC_X1,PC_H,PC_Z0); glVertex3f(PC_X0,PC_H,PC_Z0);
    glEnd();
    setMaterial(0.60f,0.50f,0.40f, 0.03f, 4.0f);
    for(int i=0;i<10;i++){
        float gy=i*0.28f;
        drawBox(PC_X0, gy, PC_Z0, PC_W, 0.02f, 0.02f);
    }

    // --- Main prep counter ---
    float qx0=PC_X0+0.20f, qz0=PC_Z0+0.20f;
    setMaterial(0.20f,0.13f,0.06f, 0.15f, 20.0f);
    drawBox(qx0, 0.0f, qz0, PC_W-0.40f, 1.05f, 1.55f);
    setMaterial(0.16f,0.10f,0.04f, 0.1f, 12.0f);
    for(int i=0;i<9;i++){
        float xi=qx0+0.15f+i*2.15f;
        drawBox(xi, 0.06f, qz0+1.50f, PC_W/9.0f-0.30f, 0.93f, 0.025f);
    }
    setMaterial(0.55f,0.56f,0.58f, 0.80f, 112.0f);
    drawBox(qx0-0.06f, 1.05f, qz0, PC_W-0.28f, 0.065f, 1.65f);
    setMaterial(0.70f,0.70f,0.72f, 0.85f, 128.0f);
    drawBox(qx0-0.06f, 1.11f, qz0,           0.022f, 0.022f, 1.65f);
    drawBox(qx0+PC_W-0.34f, 1.11f, qz0,      0.022f, 0.022f, 1.65f);
    drawBox(qx0-0.06f, 1.11f, qz0+1.628f, PC_W-0.28f, 0.022f, 0.022f);

    // --- Back shelf ---
    setMaterial(0.16f,0.10f,0.04f, 0.10f, 14.0f);
    drawBox(qx0, 0.0f, qz0, PC_W-0.40f, 4.40f, 0.30f);
    setMaterial(0.12f,0.07f,0.03f, 0.08f, 8.0f);
    drawBox(qx0, 0.0f, qz0, PC_W-0.40f, 4.40f, 0.04f);
    float keTangY[]={0.50f, 1.15f, 1.85f, 2.55f, 3.25f};
    setMaterial(0.30f,0.19f,0.09f, 0.2f, 22.0f);
    for(int i=0;i<5;i++)
        drawBox(qx0, keTangY[i], qz0, PC_W-0.40f, 0.042f, 0.28f);

    // --- Ingredient jars (prep room) ---
    struct MatHang { float r,g,b; float tr,tg,tb; } hang[]={
        {0.20f,0.12f,0.05f, 0.72f,0.82f,0.80f},
        {0.88f,0.18f,0.22f, 0.85f,0.68f,0.70f},
        {0.92f,0.58f,0.10f, 0.88f,0.80f,0.65f},
        {0.20f,0.48f,0.18f, 0.72f,0.85f,0.72f},
        {0.28f,0.15f,0.06f, 0.76f,0.70f,0.64f},
        {0.96f,0.94f,0.88f, 0.80f,0.85f,0.82f},
        {0.95f,0.92f,0.85f, 0.82f,0.88f,0.86f},
        {0.45f,0.20f,0.55f, 0.78f,0.72f,0.84f},
        {0.10f,0.12f,0.14f, 0.68f,0.72f,0.76f},
    };
    int nHang=9;
    float loStep=(PC_W-0.60f)/nHang;
    for(int i=0;i<nHang;i++){
        float lx=qx0+0.20f+i*loStep, ly=keTangY[2]+0.05f, lz=qz0+0.08f;
        setMaterial(hang[i].r,hang[i].g,hang[i].b, 0.05f, 8.0f);
        drawCylinder(lx, ly, lz, 0.055f, 0.055f, 0.20f, 14);
        glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        {
            GLfloat d[]={hang[i].tr,hang[i].tg,hang[i].tb,0.28f};
            GLfloat s[]={0.95f,0.95f,0.95f,1.0f};
            glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,  d);
            glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, s);
            glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 112.0f);
            GLfloat em[]={0,0,0,1}; glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, em);
            glColor4f(hang[i].tr,hang[i].tg,hang[i].tb,0.28f);
            drawCylinder(lx, ly, lz, 0.063f, 0.063f, 0.24f, 18);
        }
        glDepthMask(GL_TRUE); glDisable(GL_BLEND);
        setMaterial(0.65f,0.65f,0.67f, 0.75f, 80.0f);
        drawCylinder(lx, ly+0.24f, lz, 0.033f, 0.033f, 0.055f, 12);
        drawDisk(lx, ly+0.24f, lz, 0.063f, 12);
    }

    // --- Professional espresso machine ---
    float ex=PC_X0+2.5f, ez=qz0+1.75f, ey=1.12f;
    setMaterial(0.30f,0.30f,0.32f, 0.6f, 64.0f);
    drawBox(ex-0.30f, ey-0.06f, ez-0.32f, 0.60f, 0.06f, 0.64f);
    setMaterial(0.28f,0.28f,0.30f, 0.88f, 128.0f);
    drawBox(ex-0.28f, ey, ez-0.30f, 0.56f, 0.55f, 0.60f);
    setMaterial(0.38f,0.38f,0.40f, 0.9f, 128.0f);
    drawBox(ex-0.27f, ey+0.02f, ez+0.28f, 0.54f, 0.51f, 0.03f);
    setMaterial(0.85f,0.82f,0.78f, 0.5f, 48.0f);
    drawBox(ex-0.10f, ey+0.30f, ez+0.31f, 0.20f, 0.08f, 0.02f);
    setMaterial(0.52f,0.52f,0.54f, 0.8f, 96.0f);
    drawCylinder(ex-0.12f, ey, ez+0.20f, 0.042f, 0.042f, 0.20f, 12);
    drawCylinder(ex+0.08f, ey, ez+0.20f, 0.042f, 0.042f, 0.20f, 12);
    drawDisk(ex-0.12f, ey, ez+0.20f, 0.052f, 12);
    drawDisk(ex+0.08f, ey, ez+0.20f, 0.052f, 12);
    setMaterial(0.58f,0.58f,0.60f, 0.75f, 80.0f);
    drawBox(ex-0.30f, ey, ez-0.32f, 0.60f, 0.04f, 0.26f);
    setMaterial(0.45f,0.45f,0.47f, 0.6f, 48.0f);
    for(int g=0;g<5;g++){
        float gx=ex-0.26f+g*0.11f;
        drawBox(gx, ey+0.042f, ez-0.30f, 0.012f, 0.025f, 0.22f);
    }

    // Bean hopper
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    {
        GLfloat d[]={0.78f,0.88f,0.86f,0.32f};
        GLfloat s[]={0.95f,0.95f,0.95f,1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, d);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, s);
        glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 120.0f);
        GLfloat em[]={0,0,0,1}; glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, em);
        glColor4f(0.78f,0.88f,0.86f,0.32f);
        drawCylinder(ex, ey+0.55f, ez, 0.092f, 0.082f, 0.32f, 18);
    }
    glDepthMask(GL_TRUE); glDisable(GL_BLEND);
    setMaterial(0.22f,0.13f,0.05f, 0.05f, 8.0f);
    drawCylinder(ex, ey+0.57f, ez, 0.070f, 0.070f, 0.24f, 14);
    setMaterial(0.52f,0.52f,0.54f, 0.7f, 64.0f);
    drawCylinder(ex, ey+0.87f, ez, 0.042f, 0.042f, 0.08f, 12);
    drawDisk(ex, ey+0.95f, ez, 0.042f, 12);

    // --- Coffee grinder ---
    float gx2=PC_X0+5.0f, gz2=qz0+1.75f;
    setMaterial(0.18f,0.18f,0.20f, 0.75f, 96.0f);
    drawCylinder(gx2, ey, gz2, 0.115f, 0.115f, 0.48f, 18);
    setMaterial(0.28f,0.28f,0.30f, 0.8f, 96.0f);
    drawCylinder(gx2, ey+0.48f, gz2, 0.130f, 0.095f, 0.20f, 18);
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    {
        GLfloat d[]={0.75f,0.85f,0.82f,0.30f};
        GLfloat s[]={0.9f,0.9f,0.9f,1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, d);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, s);
        glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 110.0f);
        GLfloat em[]={0,0,0,1}; glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, em);
        glColor4f(0.75f,0.85f,0.82f,0.30f);
        drawCylinder(gx2, ey+0.68f, gz2, 0.085f, 0.065f, 0.28f, 16);
    }
    glDepthMask(GL_TRUE); glDisable(GL_BLEND);
    setMaterial(0.22f,0.13f,0.05f, 0.05f, 8.0f);
    drawCylinder(gx2, ey+0.70f, gz2, 0.062f, 0.062f, 0.20f, 14);
    setMaterial(0.55f,0.55f,0.57f, 0.7f, 64.0f);
    drawDisk(gx2, ey+0.96f, gz2, 0.065f, 14);
    drawCylinder(gx2, ey+0.96f, gz2, 0.035f, 0.035f, 0.05f, 10);

    // --- Ingredient cabinet ---
    float tx=PC_X0+0.20f, tz=PC_Z0+2.10f;
    setMaterial(0.22f,0.14f,0.07f, 0.15f, 18.0f);
    drawBox(tx, 0.0f, tz, 1.60f, 3.80f, 1.40f);
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    {
        GLfloat d[]={0.70f,0.82f,0.88f,0.18f};
        GLfloat s[]={0.9f,0.9f,0.9f,1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, d);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, s);
        glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 96.0f);
        GLfloat em[]={0,0,0,1}; glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, em);
        glColor4f(0.70f,0.82f,0.88f,0.18f);
        drawBox(tx+1.58f, 0.04f, tz+0.04f, 0.04f, 3.72f, 1.32f);
    }
    glDepthMask(GL_TRUE); glDisable(GL_BLEND);
    setMaterial(0.18f,0.11f,0.05f, 0.2f, 20.0f);
    drawBox(tx+1.55f, 0.0f, tz,       0.06f, 3.80f, 0.06f);
    drawBox(tx+1.55f, 0.0f, tz+1.34f, 0.06f, 3.80f, 0.06f);
    setMaterial(0.28f,0.18f,0.09f, 0.15f, 16.0f);
    for(int k=0;k<4;k++){
        float ky=0.30f+k*0.82f;
        drawBox(tx+0.04f, ky, tz+0.04f, 1.50f, 0.04f, 1.32f);
    }
    float bagColors[][3]={{0.15f,0.10f,0.06f},{0.30f,0.20f,0.10f},
                          {0.50f,0.32f,0.15f},{0.22f,0.16f,0.08f}};
    for(int k=0;k<4;k++){
        float ky=0.38f+k*0.82f;
        for(int b=0;b<3;b++){
            float bz=tz+0.10f+b*0.38f;
            setMaterial(bagColors[k][0],bagColors[k][1],bagColors[k][2], 0.1f, 8.0f);
            drawBox(tx+0.08f, ky, bz, 0.65f, 0.38f, 0.30f);
            setMaterial(0.88f,0.82f,0.72f, 0.2f, 16.0f);
            drawBox(tx+0.09f, ky+0.10f, bz+0.295f, 0.40f, 0.18f, 0.015f);
        }
    }

    // --- Hanging cup rack ---
    float krY=PC_H-0.40f, krX0=PC_X0+3.5f, krX1=PC_X0+14.0f;
    setMaterial(0.55f,0.55f,0.57f, 0.75f, 80.0f);
    drawBox(krX0, krY, -0.60f, krX1-krX0, 0.022f, 0.022f);
    drawBox(krX0, krY, +0.58f, krX1-krX0, 0.022f, 0.022f);
    for(int i=0;i<6;i++){
        float xi=krX0+i*(krX1-krX0)/5.0f;
        drawBox(xi, krY-0.22f, -0.60f, 0.022f, 0.022f, 1.20f);
        for(int jj=0;jj<3;jj++){
            float lzj=-0.45f+jj*0.45f;
            drawCylinder(xi+0.011f, krY-0.22f-0.18f, lzj, 0.006f, 0.006f, 0.18f, 6);
            glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glDepthMask(GL_FALSE);
            {
                GLfloat d[]={0.82f,0.90f,0.90f,0.20f};
                GLfloat s[]={1.0f,1.0f,1.0f,1.0f};
                glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, d);
                glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, s);
                glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 128.0f);
                GLfloat em[]={0,0,0,1}; glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, em);
                glColor4f(0.82f,0.90f,0.90f,0.20f);
                drawCylinder(xi+0.011f, krY-0.22f-0.14f-0.18f, lzj, 0.048f, 0.036f, 0.14f, 14);
            }
            glDepthMask(GL_TRUE); glDisable(GL_BLEND);
        }
    }

    // --- Glass cup stacks + shakers ---
    for(int s=0;s<4;s++){
        float sx2=PC_X0+7.0f+s*2.2f, sy=keTangY[1]+0.05f, sz2=qz0+0.12f;
        for(int ci=0;ci<4;ci++){
            glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glDepthMask(GL_FALSE);
            {
                GLfloat d[]={0.84f,0.92f,0.92f,0.22f};
                GLfloat sp2[]={1.0f,1.0f,1.0f,1.0f};
                glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, d);
                glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, sp2);
                glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 128.0f);
                GLfloat em[]={0,0,0,1}; glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, em);
                glColor4f(0.84f,0.92f,0.92f,0.22f);
                drawCylinder(sx2, sy+ci*0.095f, sz2, 0.038f, 0.048f, 0.088f, 14);
            }
            glDepthMask(GL_TRUE); glDisable(GL_BLEND);
            setMaterial(0.78f,0.86f,0.86f, 0.6f, 64.0f);
            drawDisk(sx2, sy+ci*0.095f, sz2, 0.038f, 12);
        }
    }
    for(int sh=0;sh<2;sh++){
        float shx=PC_X0+15.5f+sh*1.20f, shy=keTangY[1]+0.05f, shz=qz0+0.12f;
        setMaterial(0.70f,0.70f,0.72f, 0.85f, 112.0f);
        drawCylinder(shx, shy, shz, 0.058f, 0.046f, 0.24f, 16);
        drawDisk(shx, shy, shz, 0.058f, 14);
        drawCylinder(shx, shy+0.24f, shz, 0.046f, 0.034f, 0.08f, 14);
        setMaterial(0.60f,0.60f,0.62f, 0.8f, 96.0f);
        drawCylinder(shx, shy+0.32f, shz, 0.036f, 0.036f, 0.05f, 12);
        drawDisk(shx, shy+0.37f, shz, 0.036f, 12);
    }

    // --- Pendant lights (3) ---
    struct DenPC { float x, z; } denPC[]={
        {PC_X0+4.0f,  0.0f},
        {PC_X0+8.5f,  0.0f},
        {PC_X0+13.5f, 0.0f},
    };
    for(int i=0;i<3;i++){
        float dx=denPC[i].x, dz2=denPC[i].z, dy=PC_H;
        setMaterial(0.30f,0.28f,0.26f, 0.5f, 48.0f);
        drawCylinder(dx, dy-0.48f, dz2, 0.012f, 0.012f, 0.48f, 8);
        setMaterial(0.88f,0.72f,0.28f, 0.65f, 72.0f);
        {
            GLUquadric* q=gluNewQuadric();
            gluQuadricNormals(q, GLU_SMOOTH);
            glPushMatrix();
              glTranslatef(dx, dy-0.50f, dz2);
              glRotatef(90,1,0,0);
              gluCylinder(q, 0.0f, 0.30f, 0.26f, 22, 3);
            glPopMatrix();
            gluDeleteQuadric(q);
        }
        setMaterial(0.62f,0.50f,0.20f, 0.5f, 52.0f);
        drawCylinder(dx, dy-0.76f, dz2, 0.30f, 0.28f, 0.038f, 22);
        {
            GLfloat em[]={1.0f,0.88f,0.50f,1.0f};
            glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, em);
            setMaterial(1.0f,0.96f,0.78f, 0.9f, 80.0f);
            glPushMatrix();
              glTranslatef(dx, dy-0.50f, dz2);
              glutSolidSphere(0.072f,12,12);
            glPopMatrix();
            GLfloat noem[]={0,0,0,1};
            glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noem);
        }
    }
}

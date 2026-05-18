// ============================================================
//  architecture.cpp  –  Floor, ceiling, walls (kien_truc)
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

// ============================================================
//  Floor (San)
// ============================================================
void drawFloor()
{
    float hw = ROOM_W * 0.5f, hd = ROOM_D * 0.5f;

    // Base wood layer – single quad, no Z-fight
    {
        GLfloat d[]  = {0.52f, 0.32f, 0.16f, 1.0f};
        GLfloat s[]  = {0.12f, 0.10f, 0.08f, 1.0f};
        GLfloat a[]  = {0.08f, 0.05f, 0.02f, 1.0f};
        GLfloat em[] = {0.0f, 0.0f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,   d);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR,  s);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,   a);
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION,  em);
        glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 16.0f);
        glColor3f(0.52f, 0.32f, 0.16f);
        glBegin(GL_QUADS);
          glNormal3f(0.0f, 1.0f, 0.0f);
          glVertex3f(-hw, 0.0f, -hd);
          glVertex3f( hw, 0.0f, -hd);
          glVertex3f( hw, 0.0f,  hd);
          glVertex3f(-hw, 0.0f,  hd);
        glEnd();
    }

    // Wood grain lines – polygon offset to avoid Z-fight
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(2.0f, 2.0f);
    {
        GLfloat d[]  = {0.42f, 0.25f, 0.11f, 1.0f};
        GLfloat s[]  = {0.06f, 0.05f, 0.04f, 1.0f};
        GLfloat a[]  = {0.06f, 0.04f, 0.02f, 1.0f};
        GLfloat em[] = {0.0f, 0.0f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,   d);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR,  s);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,   a);
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION,  em);
        glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS,  8.0f);
        glColor3f(0.42f, 0.25f, 0.11f);

        int nVan = 18;
        float vanW = 0.025f;
        float step = ROOM_D / nVan;
        for(int i = 1; i < nVan; i++){
            float zv = -hd + i * step;
            glBegin(GL_QUADS);
              glNormal3f(0.0f, 1.0f, 0.0f);
              glVertex3f(-hw, 0.0f, zv);
              glVertex3f( hw, 0.0f, zv);
              glVertex3f( hw, 0.0f, zv + vanW);
              glVertex3f(-hw, 0.0f, zv + vanW);
            glEnd();
        }
    }
    glDisable(GL_POLYGON_OFFSET_FILL);
}

// ============================================================
//  Ceiling (Tran)
// ============================================================
void drawCeiling()
{
    float hw = ROOM_W * 0.5f, hd = ROOM_D * 0.5f;

    // Single ceiling quad – zero specular to prevent shimmer
    {
        GLfloat d[]  = {0.90f, 0.88f, 0.84f, 1.0f};
        GLfloat s[]  = {0.0f,  0.0f,  0.0f,  1.0f};
        GLfloat a[]  = {0.18f, 0.17f, 0.16f, 1.0f};
        GLfloat em[] = {0.0f,  0.0f,  0.0f,  1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,   d);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR,  s);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,   a);
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION,  em);
        glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 0.0f);
        glColor3f(0.90f, 0.88f, 0.84f);
        glBegin(GL_QUADS);
          glNormal3f(0.0f, -1.0f, 0.0f);
          glVertex3f(-hw, ROOM_H,  hd);
          glVertex3f( hw, ROOM_H,  hd);
          glVertex3f( hw, ROOM_H, -hd);
          glVertex3f(-hw, ROOM_H, -hd);
        glEnd();
    }

    // Ceiling beams with polygon offset
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);
    {
        GLfloat d[]  = {0.80f, 0.78f, 0.74f, 1.0f};
        GLfloat s[]  = {0.0f,  0.0f,  0.0f,  1.0f};
        GLfloat a[]  = {0.14f, 0.13f, 0.12f, 1.0f};
        GLfloat em[] = {0.0f,  0.0f,  0.0f,  1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,   d);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR,  s);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,   a);
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION,  em);
        glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 0.0f);
        glColor3f(0.80f, 0.78f, 0.74f);
        int nBeams = 5;
        float step = ROOM_W / nBeams;
        for(int i = 0; i <= nBeams; i++){
            float x = -hw + i * step;
            drawBox(x - 0.08f, ROOM_H - 0.20f, -hd, 0.16f, 0.20f, ROOM_D);
        }
    }
    glDisable(GL_POLYGON_OFFSET_FILL);
}

// ============================================================
//  Walls (Tuong)
// ============================================================
void drawWalls()
{
    float hw = ROOM_W*0.5f, hd = ROOM_D*0.5f, h = ROOM_H;

    // Back wall (-Z) – brick texture
    setMaterial(0.78f, 0.65f, 0.52f, 0.05f, 8.0f);
    glBegin(GL_QUADS);
      glNormal3f(0,0,1);
      glVertex3f(-hw,0,-hd); glVertex3f(hw,0,-hd);
      glVertex3f( hw,h,-hd); glVertex3f(-hw,h,-hd);
    glEnd();
    setMaterial(0.60f, 0.50f, 0.40f, 0.03f, 4.0f);
    for(int i=0;i<10;i++){
        float gy = i*0.28f;
        drawBox(-hw, gy, -hd+0.01f, ROOM_W, 0.02f, 0.02f);
    }

    // Left wall (-X) – outer wall
    setMaterial(0.82f, 0.70f, 0.57f, 0.05f, 8.0f);
    glBegin(GL_QUADS);
      glNormal3f(1,0,0);
      glVertex3f(-hw,0,-hd); glVertex3f(-hw,0,hd);
      glVertex3f(-hw,h,hd);  glVertex3f(-hw,h,-hd);
    glEnd();

    // Right wall (+X)
    setMaterial(0.82f, 0.70f, 0.57f, 0.05f, 8.0f);
    glBegin(GL_QUADS);
      glNormal3f(-1,0,0);
      glVertex3f(hw,0,hd); glVertex3f(hw,0,-hd);
      glVertex3f(hw,h,-hd); glVertex3f(hw,h, hd);
    glEnd();

    // Front wall (+Z) – upper section (dark)
    setMaterial(0.35f, 0.33f, 0.30f, 0.05f, 8.0f);
    glBegin(GL_QUADS);
      glNormal3f(0,0,-1);
      glVertex3f(-hw,2.6f,hd); glVertex3f(hw,2.6f,hd);
      glVertex3f( hw,h,   hd); glVertex3f(-hw,h,   hd);
    glEnd();
    // Front wall – left panel
    glBegin(GL_QUADS);
      glNormal3f(0,0,-1);
      glVertex3f(-hw,0,hd); glVertex3f(-3.0f,0,hd);
      glVertex3f(-3.0f,2.6f,hd); glVertex3f(-hw,2.6f,hd);
    glEnd();
    // Front wall – right panel
    glBegin(GL_QUADS);
      glNormal3f(0,0,-1);
      glVertex3f(3.0f,0,hd); glVertex3f(hw,0,hd);
      glVertex3f(hw,2.6f,hd); glVertex3f(3.0f,2.6f,hd);
    glEnd();

    // Glass window center
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    GLfloat ck[] = {0.55f, 0.80f, 0.90f, 0.28f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, ck);
    glColor4f(0.55f, 0.80f, 0.90f, 0.28f);
    glBegin(GL_QUADS);
      glNormal3f(0,0,-1);
      glVertex3f(-3.0f,0,hd); glVertex3f(3.0f,0,hd);
      glVertex3f(3.0f,2.6f,hd); glVertex3f(-3.0f,2.6f,hd);
    glEnd();
    glDisable(GL_BLEND);

    // Window frame
    setMaterial(0.18f, 0.14f, 0.10f, 0.2f, 16.0f);
    drawBox(-3.10f, 0.0f, hd-0.06f, 0.14f, 2.65f, 0.10f);
    drawBox( 3.00f, 0.0f, hd-0.06f, 0.14f, 2.65f, 0.10f);
    drawBox(-3.10f, 2.55f, hd-0.06f, 6.25f, 0.12f, 0.10f);
    drawBox(-1.05f, 0.0f, hd-0.05f, 0.07f, 2.55f, 0.07f);
    drawBox( 0.95f, 0.0f, hd-0.05f, 0.07f, 2.55f, 0.07f);

    // Sign board top
    setMaterial(0.10f, 0.08f, 0.06f, 0.3f, 24.0f);
    drawBox(-3.0f, 2.65f, hd-0.02f, 6.0f, 0.30f, 0.12f);
    setMaterial(0.92f, 0.55f, 0.12f, 0.5f, 48.0f);
    for(int i=0;i<6;i++){
        drawBox(-2.8f + i*0.85f, 2.70f, hd+0.02f, 0.60f, 0.20f, 0.04f);
    }
}

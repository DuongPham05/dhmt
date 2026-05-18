// ============================================================
//  door.cpp  –  Main entrance door & prep room door (cua)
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
#include "../include/door.h"

// ============================================================
//  Global door state
// ============================================================
float doorAngle     = 0.0f;   // degrees (0=closed, 90=open)
float prepDoorAngle = 0.0f;

// ============================================================
//  Internal helpers
// ============================================================

// Draw a single glass door panel with frame
static void drawGlassDoorPanel(float w, float h, float depth)
{
    // Outer frame – dark aluminium
    setMaterial(0.20f, 0.20f, 0.22f, 0.6f, 64.0f);
    // Top rail
    drawBox(0.0f, h - 0.06f, -depth*0.5f, w, 0.06f, depth);
    // Bottom rail
    drawBox(0.0f, 0.0f, -depth*0.5f, w, 0.06f, depth);
    // Left stile
    drawBox(0.0f, 0.0f, -depth*0.5f, 0.055f, h, depth);
    // Right stile
    drawBox(w - 0.055f, 0.0f, -depth*0.5f, 0.055f, h, depth);
    // Mid rail
    drawBox(0.0f, h*0.5f - 0.025f, -depth*0.5f, w, 0.05f, depth);

    // Glass panes (semi-transparent)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    {
        GLfloat d[]  = {0.55f, 0.80f, 0.90f, 0.25f};
        GLfloat s[]  = {0.95f, 0.98f, 1.00f, 1.0f};
        GLfloat em[] = {0.0f,  0.0f,  0.0f,  1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,  d);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, s);
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, em);
        glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 128.0f);
        glColor4f(0.55f, 0.80f, 0.90f, 0.25f);

        float gw = w - 0.055f * 2.0f - 0.01f;
        float bx = 0.055f + 0.005f;

        // Upper pane
        float gy1 = h*0.5f + 0.025f, gh1 = h*0.5f - 0.025f - 0.06f;
        glBegin(GL_QUADS);
          glNormal3f(0,0,1);
          glVertex3f(bx,       gy1,      0.001f);
          glVertex3f(bx+gw,    gy1,      0.001f);
          glVertex3f(bx+gw,    gy1+gh1,  0.001f);
          glVertex3f(bx,       gy1+gh1,  0.001f);
        glEnd();
        glBegin(GL_QUADS);
          glNormal3f(0,0,-1);
          glVertex3f(bx,       gy1+gh1, -0.001f);
          glVertex3f(bx+gw,    gy1+gh1, -0.001f);
          glVertex3f(bx+gw,    gy1,     -0.001f);
          glVertex3f(bx,       gy1,     -0.001f);
        glEnd();

        // Lower pane
        float gy2 = 0.06f, gh2 = h*0.5f - 0.025f - 0.06f;
        glBegin(GL_QUADS);
          glNormal3f(0,0,1);
          glVertex3f(bx,    gy2,      0.001f);
          glVertex3f(bx+gw, gy2,      0.001f);
          glVertex3f(bx+gw, gy2+gh2,  0.001f);
          glVertex3f(bx,    gy2+gh2,  0.001f);
        glEnd();
        glBegin(GL_QUADS);
          glNormal3f(0,0,-1);
          glVertex3f(bx,    gy2+gh2, -0.001f);
          glVertex3f(bx+gw, gy2+gh2, -0.001f);
          glVertex3f(bx+gw, gy2,     -0.001f);
          glVertex3f(bx,    gy2,     -0.001f);
        glEnd();
    }
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    // Handle bar
    setMaterial(0.65f, 0.65f, 0.68f, 0.85f, 128.0f);
    drawBox(w - 0.14f, h*0.48f, -0.025f, 0.025f, 0.14f, 0.05f);
}

// ============================================================
//  drawMainDoor  –  Double glass door at front wall (+Z)
// ============================================================
void drawMainDoor()
{
    float hd  = ROOM_D * 0.5f;
    float dw  = DOOR2_W;     // single leaf width  = 2.2 / 2
    float dh  = DOOR2_H;     // door height        = 2.6
    float thk = 0.06f;       // door thickness

    // Door frame fixed into wall
    setMaterial(0.18f, 0.16f, 0.14f, 0.5f, 48.0f);
    // Left jamb
    drawBox(-dw - 0.07f, 0.0f, hd - thk*2.0f, 0.07f, dh + 0.07f, thk*2.0f);
    // Right jamb
    drawBox( dw,         0.0f, hd - thk*2.0f, 0.07f, dh + 0.07f, thk*2.0f);
    // Lintel
    drawBox(-dw - 0.07f, dh,   hd - thk*2.0f, dw*2.0f + 0.14f, 0.07f, thk*2.0f);

    // --- Left door leaf (hinged at -dw, pivots inward) ---
    glPushMatrix();
      glTranslatef(-dw, 0.0f, hd - thk);
      glRotatef(-doorAngle, 0.0f, 1.0f, 0.0f);
      drawGlassDoorPanel(dw, dh, thk);
    glPopMatrix();

    // --- Right door leaf (hinged at +dw, pivots inward) ---
    glPushMatrix();
      glTranslatef(dw, 0.0f, hd - thk);
      glRotatef(180.0f, 0.0f, 1.0f, 0.0f);   // flip to face outward
      glRotatef( doorAngle, 0.0f, 1.0f, 0.0f);
      drawGlassDoorPanel(dw, dh, thk);
    glPopMatrix();

    // Door threshold (metal strip)
    setMaterial(0.50f, 0.50f, 0.52f, 0.7f, 64.0f);
    drawBox(-dw, 0.0f, hd - thk*1.5f, dw*2.0f, 0.02f, thk*1.5f);
}

// ============================================================
//  drawPrepDoor  –  Internal door to prep room
// ============================================================
void drawPrepDoor()
{
    // Prep room partition door position:
    //   x = PC_X1 (= -ROOM_W*0.5f + PC_W)
    //   z = DOOR2_ZC (= 0.0)
    float px  = PC_X1;
    float zc  = DOOR2_ZC;
    float dw  = 1.10f;   // single-leaf width
    float dh  = DOOR2_H;
    float thk = 0.05f;

    // Door frame
    setMaterial(0.24f, 0.16f, 0.09f, 0.2f, 20.0f);
    drawBox(px - thk,    0.0f, zc - dw - 0.06f, thk, dh+0.06f, 0.06f);
    drawBox(px - thk,    0.0f, zc + dw,          thk, dh+0.06f, 0.06f);
    drawBox(px - thk,    dh,   zc - dw - 0.06f,  thk, 0.06f, dw*2.0f + 0.12f);

    // Door leaf (wood panel, hinged at zc-dw)
    glPushMatrix();
      glTranslatef(px - thk, 0.0f, zc - dw);
      glRotatef(prepDoorAngle, 0.0f, 1.0f, 0.0f);

      // Panel body
      setMaterial(0.42f, 0.26f, 0.11f, 0.15f, 16.0f);
      drawBox(0.0f, 0.0f, 0.0f, thk, dh, dw*2.0f);

      // Raised panel detail
      setMaterial(0.36f, 0.22f, 0.09f, 0.1f, 12.0f);
      drawBox(thk, 0.12f, 0.10f, 0.008f, dh*0.35f, dw*2.0f-0.20f);
      drawBox(thk, dh*0.55f, 0.10f, 0.008f, dh*0.40f, dw*2.0f-0.20f);

      // Handle
      setMaterial(0.60f, 0.60f, 0.62f, 0.8f, 96.0f);
      drawBox(thk+0.005f, dh*0.44f, dw*1.6f, 0.015f, 0.12f, 0.015f);
      drawCylinder(0.0f, dh*0.44f+0.05f, dw*1.6f+0.007f, 0.010f, 0.010f, 0.055f, 8);
    glPopMatrix();
}

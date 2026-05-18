// ============================================================
//  primitives.cpp  –  Shared drawing utilities & material helpers
// ============================================================

#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <cmath>

#include "../include/primitives.h"

// ============================================================
//  Material helpers
// ============================================================
void setMaterial(float r, float g, float b, float spec, float shin)
{
    GLfloat d[]  = {r, g, b, 1.0f};
    GLfloat s[]  = {spec, spec, spec, 1.0f};
    GLfloat a[]  = {r*0.12f, g*0.12f, b*0.12f, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,   d);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR,  s);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,   a);
    glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, shin);
    GLfloat em[] = {0,0,0,1};
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, em);
    glColor3f(r, g, b);
}

void setEmissiveMaterial(float r, float g, float b,
                         float er, float eg, float eb)
{
    GLfloat d[]  = {r,  g,  b,  1.0f};
    GLfloat em[] = {er, eg, eb, 1.0f};
    GLfloat s[]  = {0.9f, 0.9f, 0.7f, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,   d);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR,  s);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION,  em);
    glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 80.0f);
    glColor3f(r, g, b);
}

// ============================================================
//  Primitive shapes
// ============================================================
void drawBox(float x, float y, float z,
             float w, float h, float d)
{
    float x0=x, x1=x+w;
    float y0=y, y1=y+h;
    float z0=z, z1=z+d;
    glBegin(GL_QUADS);
    glNormal3f( 0,-1, 0);
    glVertex3f(x0,y0,z0); glVertex3f(x1,y0,z0);
    glVertex3f(x1,y0,z1); glVertex3f(x0,y0,z1);
    glNormal3f( 0, 1, 0);
    glVertex3f(x0,y1,z1); glVertex3f(x1,y1,z1);
    glVertex3f(x1,y1,z0); glVertex3f(x0,y1,z0);
    glNormal3f( 0, 0, 1);
    glVertex3f(x0,y0,z1); glVertex3f(x1,y0,z1);
    glVertex3f(x1,y1,z1); glVertex3f(x0,y1,z1);
    glNormal3f( 0, 0,-1);
    glVertex3f(x1,y0,z0); glVertex3f(x0,y0,z0);
    glVertex3f(x0,y1,z0); glVertex3f(x1,y1,z0);
    glNormal3f(-1, 0, 0);
    glVertex3f(x0,y0,z0); glVertex3f(x0,y0,z1);
    glVertex3f(x0,y1,z1); glVertex3f(x0,y1,z0);
    glNormal3f( 1, 0, 0);
    glVertex3f(x1,y0,z1); glVertex3f(x1,y0,z0);
    glVertex3f(x1,y1,z0); glVertex3f(x1,y1,z1);
    glEnd();
}

void drawCylinder(float cx, float y0, float cz,
                  float r_bot, float r_top, float height, int seg)
{
    GLUquadric* q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);
    glPushMatrix();
      glTranslatef(cx, y0, cz);
      glRotatef(-90, 1, 0, 0);
      gluCylinder(q, r_bot, r_top, height, seg, 2);
      gluDisk(q, 0, r_bot, seg, 1);
      glTranslatef(0, 0, height);
      gluDisk(q, 0, r_top, seg, 1);
    glPopMatrix();
    gluDeleteQuadric(q);
}

void drawDisk(float cx, float y, float cz, float r, int seg)
{
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0,1,0);
    glVertex3f(cx, y, cz);
    for(int i=0; i<=seg; i++){
        float a = 2.0f*(float)M_PI*i/seg;
        glVertex3f(cx + r*cosf(a), y, cz + r*sinf(a));
    }
    glEnd();
}

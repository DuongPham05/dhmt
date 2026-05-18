// ============================================================
//  lighting.cpp  –  Pendant lamps, ceiling fans, neon sign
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
#include "../include/lighting.h"
#include "../include/scene.h"   // fanAngle

// ============================================================
//  drawCeilingFan
// ============================================================
void drawCeilingFan(float cx, float cy, float cz)
{
    setMaterial(0.28f, 0.28f, 0.30f, 0.5f, 48.0f);
    drawCylinder(cx, cy, cz, 0.022f, 0.022f, ROOM_H - cy, 8);

    setMaterial(0.32f, 0.32f, 0.34f, 0.6f, 64.0f);
    drawCylinder(cx, cy-0.14f, cz, 0.14f, 0.16f, 0.12f, 18);
    drawCylinder(cx, cy-0.26f, cz, 0.16f, 0.14f, 0.08f, 18);

    for(int i = 0; i < 4; i++){
        float a = fanAngle + i * 90.0f;
        glPushMatrix();
          glTranslatef(cx, cy-0.20f, cz);
          glRotatef(a, 0, 1, 0);
          glTranslatef(0.72f * 0.5f, 0, 0);
          glRotatef(12, 0, 0, 1);
          glRotatef(5,  1, 0, 0);
          glScalef(0.72f, 0.025f, 0.14f);
          setMaterial(0.76f, 0.72f, 0.66f, 0.3f, 32.0f);
          glutSolidCube(1.0f);
        glPopMatrix();
    }

    setEmissiveMaterial(1.0f, 0.98f, 0.90f, 0.6f, 0.58f, 0.45f);
    glPushMatrix();
      glTranslatef(cx, cy-0.29f, cz);
      glutSolidSphere(0.09f, 14, 14);
    glPopMatrix();
    GLfloat noem[]={0,0,0,1};
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noem);
}

// ============================================================
//  drawPendantLight
// ============================================================
void drawPendantLight(float cx, float cy, float cz, int lightIdx)
{
    setMaterial(0.30f, 0.28f, 0.26f, 0.5f, 48.0f);
    drawCylinder(cx, cy-0.50f, cz, 0.012f, 0.012f, 0.50f, 8);

    float lampY = cy - 0.52f;

    setMaterial(0.88f, 0.72f, 0.28f, 0.6f, 64.0f);
    glPushMatrix();
      glTranslatef(cx, lampY, cz);
      glRotatef(90, 1, 0, 0);
      GLUquadric* q = gluNewQuadric();
      gluQuadricNormals(q, GLU_SMOOTH);
      gluCylinder(q, 0.0f, 0.32f, 0.28f, 24, 4);
      gluDeleteQuadric(q);
    glPopMatrix();
    setMaterial(0.60f, 0.48f, 0.18f, 0.4f, 40.0f);
    drawCylinder(cx, lampY-0.28f, cz, 0.32f, 0.30f, 0.04f, 24);

    setEmissiveMaterial(1.0f, 0.95f, 0.75f, 0.9f, 0.75f, 0.35f);
    glPushMatrix();
      glTranslatef(cx, lampY+0.02f, cz);
      glutSolidSphere(0.075f, 14, 14);
    glPopMatrix();
    GLfloat noem2[]={0,0,0,1};
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noem2);

    if(lightOn && lightIdx < 8){
        GLenum lid = GL_LIGHT0 + lightIdx;
        GLfloat pos[]  = {cx, lampY, cz, 1.0f};
        GLfloat diff[] = {1.0f, 0.85f, 0.50f, 1.0f};
        GLfloat spec[] = {0.6f, 0.52f, 0.30f, 1.0f};
        GLfloat amb[]  = {0.06f, 0.05f, 0.03f, 1.0f};
        GLfloat sd[]   = {0.0f, -1.0f, 0.0f};
        glLightfv(lid, GL_POSITION,  pos);
        glLightfv(lid, GL_DIFFUSE,   diff);
        glLightfv(lid, GL_SPECULAR,  spec);
        glLightfv(lid, GL_AMBIENT,   amb);
        glLightfv(lid, GL_SPOT_DIRECTION, sd);
        glLightf (lid, GL_SPOT_CUTOFF,   55.0f);
        glLightf (lid, GL_SPOT_EXPONENT,  5.0f);
        glLightf (lid, GL_CONSTANT_ATTENUATION,  0.5f);
        glLightf (lid, GL_LINEAR_ATTENUATION,    0.06f);
        glLightf (lid, GL_QUADRATIC_ATTENUATION, 0.01f);
        glEnable(lid);
    }
}

// ============================================================
//  drawNeonSign  –  "DĐN Càfe"  màu hồng neon
//
//  FIX: Camera nhìn từ +X vào tường -X → trục Z bị flip:
//       Z tăng = trái màn hình, Z giảm = phải màn hình.
//  Do đó:
//    - D phải nằm ở Z LỚN NHẤT (trái màn hình)
//    - N nằm ở Z NHỎ HƠN (phải hơn)
//    - Belly của D mở về -Z (semicircle góc π/2 → 3π/2)
//    - Diagonal của N: top ở Z lớn → bottom ở Z nhỏ
//    - Tâm vòng tròn small letters dịch về -Z
// ============================================================
void drawNeonSign()
{
    float hw = ROOM_W * 0.5f;
    float xW = -hw + 0.06f;
    float yC = 2.65f;
    float zC = 0.20f;

    // --- Backing panel (dark acrylic) ---
    setMaterial(0.05f, 0.04f, 0.06f, 0.4f, 32.0f);
    drawBox(xW - 0.02f, yC - 0.55f, zC - 2.25f, 0.05f, 1.10f, 4.50f);

    // Inox frame border
    setMaterial(0.42f, 0.42f, 0.46f, 0.7f, 64.0f);
    drawBox(xW - 0.03f, yC + 0.52f,  zC - 2.27f, 0.05f, 0.028f, 4.54f);  // top
    drawBox(xW - 0.03f, yC - 0.55f,  zC - 2.27f, 0.05f, 0.028f, 4.54f);  // bottom
    drawBox(xW - 0.03f, yC - 0.55f,  zC - 2.27f, 0.05f, 1.10f,  0.028f); // left
    drawBox(xW - 0.03f, yC - 0.55f,  zC + 2.23f, 0.05f, 1.10f,  0.028f); // right

    // --- Neon pink material ---
    auto setNeonPink = [](float ri=1.0f, float gi=0.20f, float bi=0.55f){
        GLfloat em[] = {ri*0.95f, gi*0.95f, bi*0.95f, 1.0f};
        GLfloat d[]  = {ri, gi, bi, 1.0f};
        GLfloat s[]  = {1.0f, 0.80f, 0.90f, 1.0f};
        GLfloat a[]  = {ri*0.06f, gi*0.06f, bi*0.06f, 1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,  d);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, s);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,  a);
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, em);
        glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, 90.0f);
        glColor3f(ri, gi, bi);
        (void)ri; (void)gi; (void)bi;
    };
    setNeonPink();

    float dep = 0.052f;   // protrudes slightly from wall (+X)
    float T   = 0.036f;   // tube diameter / stroke width

    // nBox: vẽ segment tại (xW, yB, zL), kích thước (dep × yLen × zLen)
    auto nBox = [&](float zL, float yB, float zLen, float yLen){
        drawBox(xW, yB, zL, dep, yLen, zLen);
    };

    // -------------------------------------------------------
    //  Kích thước ký tự
    // -------------------------------------------------------
    float capW  = 0.72f;   // width mỗi chữ hoa
    float capGap= 0.14f;   // khoảng cách giữa chữ hoa
    float midGap= 0.22f;   // khoảng giữa "DĐN" và "càfe"
    float smW   = 0.36f;   // width mỗi chữ nhỏ
    float smGap = 0.10f;   // khoảng cách giữa chữ nhỏ

    // Tổng width → center theo zC
    // Camera flip Z: D ở Z lớn nhất (trái màn hình)
    float totalW = 3*capW + 2*capGap + midGap + 4*smW + 3*smGap;
    float zEnd   = zC + totalW * 0.5f;  // Z lớn nhất = cạnh trái màn hình

    // Vị trí bắt đầu (zS = cạnh trái của ký tự trong world = Z lớn)
    // mỗi ký tự chiếm [zS - capW, zS], vẽ nội tâm từ zS về -Z
    float zD  = zEnd;                          // D:  [zEnd-capW .. zEnd]
    float zD2 = zD  - capW - capGap;           // Đ:  tiếp theo về -Z
    float zN  = zD2 - capW - capGap;           // N
    float zSm = zN  - capW - midGap;           // bắt đầu small letters

    // small letters cũng đi về -Z
    float zc  = zSm;
    float za  = zc  - smW - smGap;
    float zf  = za  - smW - smGap;
    float ze  = zf  - smW - smGap;

    // -------------------------------------------------------
    //  Chữ D  (zS = điểm Z lớn nhất của ký tự, width = capW)
    //  Upright bên PHẢI chữ (zS - T .. zS)  → nBox(zS-T, ...)
    //  Belly mở về -Z: semicircle π/2 → 3π/2
    // -------------------------------------------------------
    auto drawD = [&](float zS){
        float r   = 0.36f;
        float zUp = zS - T;            // upright ở cạnh phải (Z lớn hơn)
        float zCC = zS - 0.32f;        // tâm belly về phía -Z
        float yCC = yC - 0.01f;

        nBox(zUp, yC - 0.36f, T,     0.72f);   // vertical stroke
        nBox(zS - 0.32f, yC - 0.36f, 0.32f, T); // bottom rail
        nBox(zS - 0.32f, yC + 0.32f, 0.32f, T); // top rail

        int ns = 8;
        for(int i = 0; i < ns; i++){
            // Semicircle mở về -Z: góc từ π/2 đến 3π/2
            float a0 = (float)M_PI*0.5f + i*(float)M_PI/ns;
            float a1 = a0 + (float)M_PI/ns;
            float ym = yCC + r*(sinf(a0)+sinf(a1))*0.5f;
            float zl = zCC + r*cosf(a0);
            float zr = zCC + r*cosf(a1);
            if(zl > zr){ float t=zl; zl=zr; zr=t; }
            nBox(zl, ym - T*0.5f, zr - zl + 0.003f, T);
        }
    };

    // -------------------------------------------------------
    //  Chữ Đ  (D + gạch ngang)
    // -------------------------------------------------------
    auto drawDd = [&](float zS){
        drawD(zS);
        // crossbar từ zS+0.05 đến zS-capW (xuyên qua chữ D)
        nBox(zS - capW, yC - 0.02f, capW + 0.05f, T);
    };

    // -------------------------------------------------------
    //  Chữ N
    //  Left upright ở Z nhỏ (zS - capW), right upright ở zS - T
    //  Diagonal: top-RIGHT (Z lớn) → bottom-LEFT (Z nhỏ)
    // -------------------------------------------------------
    auto drawN = [&](float zS){
        float h  = 0.72f;
        float w2 = 0.52f;
        float zL = zS - w2 - T;   // left upright start
        float zR = zS - T;        // right upright start

        nBox(zL, yC - h*0.5f, T, h);   // left upright
        nBox(zR, yC - h*0.5f, T, h);   // right upright

        // Diagonal: bắt đầu top-right (zR+T, yC+h/2) → bottom-left (zL, yC-h/2)
        int ns = 10;
        for(int i = 0; i < ns; i++){
            float t0 = (float)i/ns,      t1 = (float)(i+1)/ns;
            // Z giảm từ zR+T về zL (tức là đi về -Z)
            float z0 = (zR+T) - t0*(zR+T - zL);
            float z1 = (zR+T) - t1*(zR+T - zL);
            float y0 = yC + h*0.5f - t0*h;
            float y1 = yC + h*0.5f - t1*h;
            float ym = (y0+y1)*0.5f;
            if(z0 > z1){ float tmp=z0; z0=z1; z1=tmp; }
            nBox(z0, ym - T*0.5f, z1 - z0 + 0.003f, T);
        }
    };

    // Vẽ chữ hoa
    drawD (zD);
    drawDd(zD2);
    drawN (zN);

    // -------------------------------------------------------
    //  Small letters: c à f e
    //  Mỗi ký tự chiếm [zX - smW .. zX], tâm = zX - smW/2
    //  Tâm vòng tròn: zCC = zX - rSm  (về phía -Z)
    // -------------------------------------------------------
    float Ts   = 0.026f;
    float rSm  = 0.14f;
    float ys   = yC - 0.19f;
    float yts  = yC + 0.09f;
    float ymid2= (ys + yts)*0.5f;

    auto nSBox = [&](float zL, float yB, float zLen, float yLen){
        drawBox(xW, yB, zL, dep, yLen, zLen);
        (void)Ts;
    };

    // ------ c ------
    {
        int   ns  = 10;
        float r   = rSm;
        float zCC = zc - r;       // tâm ở -Z
        float yCC = ymid2;
        for(int i = 0; i < ns; i++){
            float a0 = (float)M_PI*0.18f + i*(float)M_PI*1.64f/ns;
            float a1 = a0 + (float)M_PI*1.64f/ns;
            float ym = yCC + r*(sinf(a0)+sinf(a1))*0.5f;
            float zl = zCC + r*cosf(a0);
            float zr = zCC + r*cosf(a1);
            if(zl > zr){ float t=zl; zl=zr; zr=t; }
            nSBox(zl, ym - Ts*0.5f, zr - zl + 0.002f, Ts);
        }
    }

    // ------ à ------
    {
        // Vòng tròn
        int   ns  = 14;
        float r   = rSm;
        float zCC = za - r;       // tâm ở -Z
        float yCC = ymid2;
        for(int i = 0; i < ns; i++){
            float a0 = (float)i*2*(float)M_PI/ns;
            float a1 = a0 + 2*(float)M_PI/ns;
            float ym = yCC + r*(sinf(a0)+sinf(a1))*0.5f;
            float zl = zCC + r*cosf(a0);
            float zr = zCC + r*cosf(a1);
            if(zl > zr){ float t=zl; zl=zr; zr=t; }
            nSBox(zl, ym - Ts*0.5f, zr - zl + 0.002f, Ts);
        }
        // Nét dọc bên phải: ở za - Ts (cạnh phải của ký tự trong world = Z lớn hơn)
        nSBox(za - Ts, ys, Ts, yts - ys);

        // Dấu huyền ` : nghiêng từ upper-left (Z lớn hơn) → lower-right (Z nhỏ hơn)
        // Nhìn từ camera: dấu huyền đi từ trên-trái → dưới-phải
        {
            int   ns2 = 4;
            float az0 = za - smW*0.15f;   // Z lớn hơn = trái màn hình
            float az1 = za - smW*0.55f;   // Z nhỏ hơn = phải màn hình
            float ay0 = yts + 0.10f;
            float ay1 = yts + 0.02f;
            for(int i = 0; i < ns2; i++){
                float tt = (float)i/ns2;
                float zl = az0 + tt*(az1 - az0);
                float yb = ay0 + tt*(ay1 - ay0);
                nSBox(zl, yb, (az1 - az0)/ns2 + 0.002f, Ts);
            }
        }
    }

    // ------ f ------
    {
        float zVert = zf - rSm*0.5f - Ts;   // nét dọc
        nSBox(zVert, ys, Ts, yts - ys);

        // Crossbar
        nSBox(zf - rSm*0.1f - smW*0.65f, ymid2 + 0.01f, smW*0.65f, Ts);

        // Top curl (mở về -Z)
        int   ns = 6;
        float r  = rSm*0.38f;
        float zCC= zVert - r;
        float yCC= yts - r;
        for(int i = 0; i < ns; i++){
            float a0 = (float)M_PI*0.5f + i*(float)M_PI/ns;
            float a1 = a0 + (float)M_PI/ns;
            float ym = yCC + r*(sinf(a0)+sinf(a1))*0.5f;
            float zl = zCC + r*cosf(a0);
            float zr = zCC + r*cosf(a1);
            if(zl > zr){ float t=zl; zl=zr; zr=t; }
            nSBox(zl, ym - Ts*0.5f, zr - zl + 0.002f, Ts);
        }
    }

    // ------ e ------
    {
        int   ns  = 12;
        float r   = rSm;
        float zCC = ze - r;       // tâm ở -Z
        float yCC = ymid2;
        for(int i = 0; i < ns; i++){
            float a0 = (float)M_PI*(-0.12f) + i*(float)M_PI*2.12f/ns;
            float a1 = a0 + (float)M_PI*2.12f/ns;
            float ym = yCC + r*(sinf(a0)+sinf(a1))*0.5f;
            float zl = zCC + r*cosf(a0);
            float zr = zCC + r*cosf(a1);
            if(zl > zr){ float t=zl; zl=zr; zr=t; }
            nSBox(zl, ym - Ts*0.5f, zr - zl + 0.002f, Ts);
        }
        // Mid-bar của e
        nSBox(ze - smW*0.85f, ymid2 - Ts*0.5f, smW*0.85f, Ts);
    }

    // Reset emission
    GLfloat noem[] = {0,0,0,1};
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noem);

    // --- Halo light (GL_LIGHT7) – pink glow ---
    {
        GLenum lid = GL_LIGHT7;
        GLfloat pos[]  = { -hw+0.40f, yC, zC, 1.0f };
        GLfloat diff[] = { 0.90f, 0.25f, 0.55f, 1.0f };
        GLfloat spec[] = { 0.40f, 0.10f, 0.25f, 1.0f };
        GLfloat amb[]  = { 0.08f, 0.02f, 0.05f, 1.0f };
        glLightfv(lid, GL_POSITION, pos);
        glLightfv(lid, GL_DIFFUSE,  diff);
        glLightfv(lid, GL_SPECULAR, spec);
        glLightfv(lid, GL_AMBIENT,  amb);
        glLightf (lid, GL_SPOT_CUTOFF, 180.0f);
        glLightf (lid, GL_CONSTANT_ATTENUATION,  0.5f);
        glLightf (lid, GL_LINEAR_ATTENUATION,    0.16f);
        glLightf (lid, GL_QUADRATIC_ATTENUATION, 0.03f);
        glEnable(lid);
    }
}
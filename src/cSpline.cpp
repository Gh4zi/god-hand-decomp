#include "cSpline.h"
#include "libvu0.h"

/* from four points to the numbers of the curve */
static f32 SplineMtx[4][4] __attribute__((aligned(16))) = {
    {1.0f, -11.0f / 6.0f, 1.0f, -1.0f / 6.0f},
    {0.0f, 3.0f, -2.5f, 0.5f},
    {0.0f, -1.5f, 2.0f, -0.5f},
    {0.0f, 1.0f / 3.0f, -0.5f, 1.0f / 6.0f}};

cSpline Spline;

void cSpline::setBasePoint(cVec *pPoint) {
    cVec v;
    v.set(pPoint[0].x, pPoint[1].x, pPoint[2].x, pPoint[3].x);
    sceVu0ApplyMatrix(v, SplineMtx, v);
    m_Coef[0].x = v.x;
    m_Coef[1].x = v.y;
    m_Coef[2].x = v.z;
    m_Coef[3].x = v.w;
    v.set(pPoint[0].y, pPoint[1].y, pPoint[2].y, pPoint[3].y);
    sceVu0ApplyMatrix(v, SplineMtx, v);
    m_Coef[0].y = v.x;
    m_Coef[1].y = v.y;
    m_Coef[2].y = v.z;
    m_Coef[3].y = v.w;
    v.set(pPoint[0].z, pPoint[1].z, pPoint[2].z, pPoint[3].z);
    sceVu0ApplyMatrix(v, SplineMtx, v);
    m_Coef[0].z = v.x;
    m_Coef[1].z = v.y;
    m_Coef[2].z = v.z;
    m_Coef[3].z = v.w;
}

void cSpline::getPoint(cVec &out, f32 rate) {
    cVec v;
    out = m_Coef[3];
    sceVu0ScaleVectorXYZ(v, out, rate);
    sceVu0AddVector(out, v, m_Coef[2]);
    sceVu0ScaleVectorXYZ(v, out, rate);
    sceVu0AddVector(out, v, m_Coef[1]);
    sceVu0ScaleVectorXYZ(v, out, rate);
    sceVu0AddVector(out, v, m_Coef[0]);
    out.w = 1.0f;
}

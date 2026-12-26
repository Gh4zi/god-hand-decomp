#include "cCamera.h"
#include "include_asm.h"
#include "display.h"
#include "libvu0.h"
#include "math.h"
#include "mtx.h"

cCamera::cCamera() {
    m_ScreenMtx.setUnit();
    m_ClipMtx.setUnit();
    m_ClipMtx2.setUnit();
    m_ClipMtxWide.setUnit();
    m_ProjMtx.setUnit();
    m_ViewMtx.setUnit();
    m_ParentMtx.setUnit();
    cCamera::reset();
}

void cCamera::init() {
    reset();
}

void cCamera::setMode(eMode mode) {
}

void cCamera::reset() {
    m_Target = cVec(0.0f, 0.0f, 0.0f);
    m_Pos = cVec(2.8f, 2.1f, 2.8f);
    m_Rot = calcRotation(m_Pos, m_Target);
    cMatrix mtx; /* not used */
    MtxInitRotVec(mtx, m_Rot, 4);
    m_Up = cVec(0.0f, 1.0f, 0.0f);
    m_Fov = 31.0f;
    field_0x1c0 = 0;
    resetVib();
}

INCLUDE_ASM(calcRotation__C7cCameraRC4cVecT1);

cVec cCamera::getScreenPos(const cVec &pos) const {
    cVec screen;
    sceVu0ApplyMatrix(screen, m_ScreenMtx, pos);
    screen.x = screen.x / screen.w + (DISPLAY_W / 2 - 0x800);
    screen.y = screen.y / screen.w + (DISPLAY_H / 2 - 0x800);
    screen.z = screen.w;
    return screen;
}

void cCamera::resetVib() {
    m_VibAngleY = 0.0f;
    m_VibWidthY = 0.0f;
    m_VibDampY = 0.0f;
    m_VibSpeedY = 0.0f;
    m_VibTimeY = 0;
    m_VibAngleX = 0.0f;
    m_VibWidthX = 0.0f;
    m_VibDampX = 0.0f;
    m_VibSpeedX = 0.0f;
    m_VibTimeX = 0;
}

void cCamera::moveVib() {
    if (m_VibTimeY) {
        m_VibWidthY *= m_VibDampY;
        m_VibAngleY += m_VibSpeedY;
        m_VibAngleY = Adjust_theta(m_VibAngleY);
        m_VibTimeY--;
    }
    if (m_VibTimeX) {
        m_VibWidthX *= m_VibDampX;
        m_VibAngleX += m_VibSpeedX;
        m_VibAngleX = Adjust_theta(m_VibAngleX);
        m_VibTimeX--;
    }
}

void cCamera::move() {
    calc();
    moveVib();
    update();
}

INCLUDE_ASM(updateView__7cCamera);

INCLUDE_ASM(update__7cCamera);

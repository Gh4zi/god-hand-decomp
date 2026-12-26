#include <new>
#include "cOl21.h"
#include "bit.h"
#include "capVu0.h"
#include "cCollisionScroll.h"
#include "cEmManage.h"
#include "cObjBaseArray.h"
#include "fpu.h"
#include "libvu0.h"
#include "math.h"
#include "objId.h"
#include "pl00.h"
#include "rnd.h"
#include "include_asm.h"

static void (cOl21::*R0_func[])() = {
    &cOl21::R0_move,
    &cOl21::R0_die
};

cOl21::cOl21() {
    for (int i = 0; i < WALL_NUM; i++) {
        m_pWall[i] = 0;
    }
    m_pFloor = 0;
}

cOl21::~cOl21() {
    releaseCollision();
}

int cOl21::Initialize() {
    cOmBase::Initialize();
    createCollision();
    return 1;
}

void cOl21::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        m_CollTimer -= g_EmManage.GetSpeedRate();
        if (m_CollTimer < 0.0f) {
            m_CollTimer = 0.0f;
        }
        moveEnd();
    }
}

INCLUDE_ASM(R0_move__5cOl21);

void cOl21::R0_die() {
    dieCommon();
}

void cOl21::initMove(const cVec &from, const cVec &to, f32 time) {
    m_BasePos = *m_pPos;
    m_From = from;
    m_To = to;
    cVec way = to - from;
    f32 count = time * fRand0_1();
    m_Speed.x = way.x / time;
    m_Speed.y = 0.0f;
    m_Speed.z = way.z / time;
    m_pPos->x = from.x + m_Speed.x * count;
    m_pPos->z = from.z + m_Speed.z * count;
    bool isReverse = (Rnd() & 1) == 0;
    if (isReverse) {
        m_Speed.x = -m_Speed.x;
        m_Speed.z = -m_Speed.z;
    }
}

void cOl21::createCollision() {
    AK_HIT_INFO attr[] = {
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL },
        { AK_HIT_INFO::MATERIAL_ROCK, AK_HIT_INFO::KIND_FLOOR }
    };
    f32 size = 4.2f;
    f32 quarter = PI / 2.0f;
    for (int i = 0; i < 4; i++) {
        f32 ang = quarter * i;
        cVec ofs(0.0f, 1.0f, -(4.2f - 0.5f) / 2.0f);
        cVec rot(0.0f, ang - PI, 0.0f);
        m_pWall[i] = g_CollScr.createBoard(this, &m_Mtx, ofs, rot, size - 0.25f, 2.0f, attr[0]);
    }
    for (int i = 0; i < 4; i++) {
        f32 ang = quarter * i;
        cVec ofs(0.0f, 1.0f, -(4.2f + 1.2f) / 2.0f);
        cVec rot(0.0f, ang - PI, 0.0f);
        m_pWall[i + 4] = g_CollScr.createBoard(this, &m_Mtx, ofs, rot, size + 1.2f, 2.0f, attr[0]);
    }
    cVec rot(-PI / 2.0f, 0.0f, 0.0f);
    m_pFloor = g_CollScr.createBoard(this, &m_Mtx, cVec(0.0f, 0.0f, 0.0f), rot, size - 0.5f, size - 0.5f, attr[1]);
}

void cOl21::releaseCollision() {
    for (int i = 0; i < WALL_NUM; i++) {
        if (m_pWall[i]) {
            g_CollScr.release((cCollisionScrollBox *)m_pWall[i]);
            m_pWall[i] = 0;
        }
    }
    if (m_pFloor) {
        g_CollScr.release((cCollisionScrollBox *)m_pFloor);
        m_pFloor = 0;
    }
}

void cOl21::setCollisionActive(bool on, f32 time) {
    for (int i = 0; i < WALL_NUM; i++) {
        if (on == true) {
            bitOn(m_pWall[i]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
        } else {
            bitOff(m_pWall[i]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
        }
    }
    m_CollTimer = time;
}

int cOl21::isNear(const cVec &pos, f32 distance) {
    int ret = 0;
    if (capVu0MagnitudeSqXZ(pos, *m_pPos) <= distance) {
        ret = 1;
    }
    return ret;
}

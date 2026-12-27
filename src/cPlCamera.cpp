#include "cPlCamera.h"
#include "include_asm.h"
#include "bit.h"
#include "cCamera.h"
#include "cCollisionScroll.h"
#include "capVu0.h"
#include "cEmManage.h"
#include "mtx.h"
#include "objId.h"
#include "pl00.h"
#include "rnd.h"
#include "Sys.h"

typedef void (cCamera::*CAMERA_FUNC)();

cPlCamera::cPlCamera() {
    m_PlFlag = 0;
    m_Mode = MODE_NORMAL;
    m_ModeOld = MODE_NORMAL;
    m_AddHeight = 0.0f;
    m_AddHeightWall = 0.0f;
}

cPlCamera::~cPlCamera() {
}

void cPlCamera::calc() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_PL_CAMERA) {
        return;
    }
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_CAMERA) {
        return;
    }
    CAMERA_FUNC func[] = { (CAMERA_FUNC)&cPlCamera::moveNormal, (CAMERA_FUNC)&cPlCamera::moveSubjective };
    (this->*func[m_Mode])();
    m_Rot = calcRotation(m_Pos, m_Target);
}

void cPlCamera::SetNormalZoomOutMode(SET_PL_CAM_ZOOM_OUT_PARAM *param, bool keep) {
    if (param) {
        m_Normal.m_pObj = param->m_pObj;
        m_Normal.m_Offset = param->m_Offset;
        m_Normal.m_Rot = param->m_Rot;
        m_Normal.m_Dist = param->m_Dist;
    } else if (Sys.m_RoomNo != 0x104) {
        m_Normal.m_pObj = Getplayer();
        m_Normal.m_Offset.x = -0.2f;
        m_Normal.m_Offset.y = 1.06f;
        m_Normal.m_Offset.z = 0.0f;
        m_Normal.m_Rot.x = 0.07f;
        m_Normal.m_Rot.y = 0.0f;
        m_Normal.m_Rot.z = 0.0f;
        m_Normal.m_Dist = 4.0f;
    } else {
        m_Normal.m_pObj = Getplayer();
        m_Normal.m_Offset.x = -0.2f;
        m_Normal.m_Offset.y = 1.16f;
        m_Normal.m_Offset.z = 0.0f;
        m_Normal.m_Rot.x = 0.05f;
        m_Normal.m_Rot.y = 0.0f;
        m_Normal.m_Rot.z = 0.0f;
        m_Normal.m_Dist = 4.0f;
    }
    m_Now = m_Normal;
    field_0x51c = 0;
    m_ModeOld = m_Mode;
    m_Mode = MODE_NORMAL;
    m_PlFlag = 0;
    if (keep) {
        setCamUpdate(1);
    } else {
        setCamUpdate(0);
    }
    m_ParentMtx.setUnit();
}

void cPlCamera::moveNormal() {
    if (((pl00 *)Getplayer())->field_0x5d8 != 4) {
        calcNormal();
    } else {
        calcFixedAngle();
    }
}

INCLUDE_ASM(calcNormal__9cPlCamera);

INCLUDE_ASM(calcFixedAngle__9cPlCamera);

void cPlCamera::moveSubjective() {
    CAMERA_FUNC func[] = { (CAMERA_FUNC)&cPlCamera::startSubjective, (CAMERA_FUNC)&cPlCamera::lookSubjective };
    (this->*func[m_SubjectiveStep])();
}

void cPlCamera::startSubjective() {
    if (Getplayer()) {
        m_SubjectivePos = *m_Subjective.m_pObj->m_pPos;
        cMatrix mtx;
        cVec pos;
        MtxInitRotVec(mtx, m_Subjective.m_pObj->m_Rot, 0);
        mtx.m[3][0] = m_Subjective.m_pObj->m_pPos->x;
        mtx.m[3][1] = m_Subjective.m_pObj->m_pPos->y;
        mtx.m[3][2] = m_Subjective.m_pObj->m_pPos->z;
        sceVu0ApplyMatrix(pos, mtx, m_Subjective.m_Offset);
        m_Pos.x += (pos.x - m_Pos.x) * 0.25f;
        m_Pos.y += (pos.y - m_Pos.y) * 0.25f;
        m_Pos.z += (pos.z - m_Pos.z) * 0.25f;
        MtxInitRotVec(mtx, m_Subjective.m_pObj->m_Rot, 0);
        m_Target.x = mtx.m[2][0] + m_Pos.x;
        m_Target.y = mtx.m[2][1] + m_Pos.y;
        m_Target.z = mtx.m[2][2] + m_Pos.z;
        m_InterpUp = cVec(0.0f, 1.0f, 0.0f);
        if (m_SubjectiveTime) {
            m_SubjectiveTime--;
        } else {
            m_SubjectiveStep = SUBJECTIVE_LOOK;
            m_PlFlag &= ~(1 << PL_FLAG_SUBJECTIVE_START);
        }
    }
}

void cPlCamera::lookSubjective() {
    pl00 *pl = (pl00 *)Getplayer();
    if (pl == NULL) {
        return;
    }
    cMatrix mtx;
    if (pl->m_Rno0 != 0 || pl->m_Rno1 != 0) {
        cVec pos(*m_Subjective.m_pObj->m_pPos);
        if (pl->m_Rno0 != 0 || pl->m_Rno1 != 2) {
            m_Subjective.m_Dist += PI / 10.0f;
            if (m_Subjective.m_Dist > PI) {
                m_Subjective.m_Dist -= PI;
            }
            pos.y += capVu0Sin(m_Subjective.m_Dist) * 0.05f;
        } else {
            m_Subjective.m_Dist += PI / 15.0f;
            if (m_Subjective.m_Dist > PI) {
                m_Subjective.m_Dist -= PI;
            }
            pos.y += capVu0Sin(m_Subjective.m_Dist) * 0.05f;
        }
        m_SubjectivePos = pos;
        MtxInitRotVec(mtx, m_Subjective.m_pObj->m_Rot, 0);
        mtx.m[3][0] = pos.x;
        mtx.m[3][1] = pos.y;
        mtx.m[3][2] = pos.z;
        sceVu0ApplyMatrix(m_Pos, mtx, m_Subjective.m_Offset);
    } else {
        MtxInitRotVec(mtx, m_Subjective.m_pObj->m_Rot, 0);
        mtx.m[3][0] = m_SubjectivePos.x;
        mtx.m[3][1] = m_SubjectivePos.y;
        mtx.m[3][2] = m_SubjectivePos.z;
        sceVu0ApplyMatrix(m_Pos, mtx, m_Subjective.m_Offset);
    }
    f32 rateX = 0.0f;
    f32 rateY = 0.0f;
    f32 stickX = Sys.m_Key.m_Rx;
    f32 keyY = Sys.m_Key.m_Ry;
    if (stickX < 0.0f) {
        stickX = -stickX;
    }
    f32 stickY = keyY;
    if (stickY < 0.0f) {
        stickY = -stickY;
    }
    if (stickX > 60.0f) {
        rateX = (stickX - 60.0f) / 68.0f;
    }
    if (stickY > 60.0f) {
        rateY = (stickY - 60.0f) / 68.0f;
    }
    if (Sys.m_Key.m_Rx > 60) {
        m_Subjective.m_Rot.y += rateX * (-2.5f * (PI / 180.0f));
        if (m_Subjective.m_Rot.y < -50.0f * (PI / 180.0f)) {
            m_Subjective.m_Rot.y = -50.0f * (PI / 180.0f);
        }
    } else if (Sys.m_Key.m_Rx < -60) {
        m_Subjective.m_Rot.y += rateX * (2.5f * (PI / 180.0f));
        if (m_Subjective.m_Rot.y > 50.0f * (PI / 180.0f)) {
            m_Subjective.m_Rot.y = 50.0f * (PI / 180.0f);
        }
    }
    if (Sys.m_Key.m_Ry > 60) {
        m_Subjective.m_Rot.x += rateY * (-2.5f * (PI / 180.0f));
        if (m_Subjective.m_Rot.x < -40.0f * (PI / 180.0f)) {
            m_Subjective.m_Rot.x = -40.0f * (PI / 180.0f);
        }
    } else if (Sys.m_Key.m_Ry < -60) {
        m_Subjective.m_Rot.x += rateY * (2.5f * (PI / 180.0f));
        if (m_Subjective.m_Rot.x > 40.0f * (PI / 180.0f)) {
            m_Subjective.m_Rot.x = 40.0f * (PI / 180.0f);
        }
    }
    cVec rot(m_Subjective.m_Rot);
    rot.y = Adjust_theta(rot.y + m_Subjective.m_pObj->m_Rot.y);
    MtxInitRotVec(mtx, rot, 0);
    m_Target.x = mtx.m[2][0] + m_Pos.x;
    m_Target.y = mtx.m[2][1] + m_Pos.y;
    m_Target.z = mtx.m[2][2] + m_Pos.z;
    m_InterpUp = cVec(0.0f, 1.0f, 0.0f);
}

void cPlCamera::setCamUpdate(u32 keep) {
    if (!CamWork()) {
        return;
    }
    field_0x51c = 0;
    if (keep) {
        m_Pos = CamWork()->m_Pos;
        m_Target = CamWork()->m_Target;
        m_Fov = CamWork()->m_Fov;
    } else {
        cMatrix mtx;
        cVec target;
        MtxInitRotVec(mtx, m_Now.m_pObj->m_Rot, 0);
        mtx.m[3][0] = m_Now.m_pObj->m_pPos->x;
        mtx.m[3][1] = m_Now.m_pObj->m_pPos->y;
        mtx.m[3][2] = m_Now.m_pObj->m_pPos->z;
        sceVu0ApplyMatrix(target, mtx, m_Now.m_Offset);
        m_Target = target;
        cVec pos;
        cVec dist;
        cVec rot(m_Now.m_pObj->m_Rot.x + m_Now.m_Rot.x, m_Now.m_pObj->m_Rot.y + m_Now.m_Rot.y, m_Now.m_pObj->m_Rot.z);
        Adjust_theta_vec(rot);
        MtxInitRotVec(mtx, rot, 0);
        mtx.m[3][0] = target.x;
        mtx.m[3][1] = target.y;
        mtx.m[3][2] = target.z;
        dist.set(0.0f, 0.0f, -m_Now.m_Dist);
        sceVu0ApplyMatrix(pos, mtx, dist);
        m_Pos = pos;
        m_InterpUp = cVec(0.0f, 1.0f, 0.0f);
        m_Fov = 31.0f;
    }
}

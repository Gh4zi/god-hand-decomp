#include "cObjBase.h"
#include "include_asm.h"
#include "capVu0.h"
#include "espSys.h"
#include "math.h"
#include "motion.h"
#include "mtx.h"
#include "string.h"
#include "Sys.h"

cObjBase::cObjBase() {
    m_pClassName = "cObjBase";
    memset(&field_0x4a8, 0, sizeof(field_0x4a8));
    field_0x4a0 = -1;
    field_0x4b4 = 0;
    field_0x4b0 = 0;
    field_0x4a4 = 0;
    m_pShadowData = 0;
    field_0x420 = 0;
}

cObjBase::~cObjBase() {
}

void cObjBase::R0_scenario() {
    switch (m_Rno1) {
    case SCENARIO_NONE: break;
    case SCENARIO_MOTION: R1_motion(); break;
    case SCENARIO_MOTION_TURN: R1_motionTurn(); break;
    case SCENARIO_MOTION_MOVE: R1_motionMove(); break;
    case SCENARIO_MOTION_MOVE_ROT: R1_motionMoveRot(); break;
    case SCENARIO_MOTION_FIX: R1_motionFix(); break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    }
}

void cObjBase::R1_motion() {
    switch (m_Rno2) {
    case 0:
        setMotionInfo(this, (u32)field_0x428, (u32)field_0x42c, (u32)field_0x438, field_0x440, field_0x430, field_0x434);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        break;
    case 2:
        moveMotion(this);
        break;
    }
}

void cObjBase::R1_motionTurn() {
    switch (m_Rno2) {
    case 0:
        setMotionInfo(this, (u32)field_0x428, (u32)field_0x42c, (u32)field_0x438, field_0x440, field_0x430, field_0x434);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        turnTo(m_ScenarioPos, m_ScenarioTurn);
        addNullSpeed(1.0f);
        break;
    case 2:
        moveMotion(this);
        turnTo(m_ScenarioPos, m_ScenarioTurn);
        addNullSpeed(1.0f);
        break;
    }
}

void cObjBase::R1_motionMove() {
    switch (m_Rno2) {
    case 0:
        setMotionInfo(this, (u32)field_0x428, (u32)field_0x42c, (u32)field_0x438, field_0x440, field_0x430, field_0x434);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed(1.0f);
        break;
    case 2:
        moveMotion(this);
        addNullSpeed(1.0f);
        break;
    }
}

void cObjBase::R1_motionMoveRot() {
    switch (m_Rno2) {
    case 0:
        setMotionInfo(this, (u32)field_0x428, (u32)field_0x42c, (u32)field_0x438, field_0x440, field_0x430, field_0x434);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cObjBase::R1_motionFix() {
    switch (m_Rno2) {
    case 0:
        setMotionInfo(this, (u32)field_0x428, (u32)field_0x42c, (u32)field_0x438, field_0x440, field_0x430, field_0x434);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        field_0x340.GetEulerXYZ(m_Rot);
        VecCopy(*m_pPos, field_0x310);
        break;
    case 2:
        moveMotion(this);
        field_0x340.GetEulerXYZ(m_Rot);
        VecCopy(*m_pPos, field_0x310);
        break;
    }
}

void cObjBase::KageInit(GP_KAGE_WORK *work, _COBJBASE_SHADOWDATA *data) {
    m_pShadowData = data;
    m_pKageWork = work;
    for (int i = 0; i < 2; i++) {
        Gp_init_kage(&m_pKageWork[i]);
    }
}

INCLUDE_ASM(KageDraw__8cObjBase);

void cObjBase::addNullSpeed(f32 rate) {
    if (!(Sys.m_Flag5e4[0] & 0x20000000)) {
        cVec speed;
        speed.x = field_0x330.x * m_Scale.x * rate;
        speed.y = field_0x330.y * m_Scale.y * rate;
        speed.z = field_0x330.z * m_Scale.z * rate;
        VecRotVec(speed, speed, m_Rot, 0);
        m_pPos->x += speed.x;
        m_pPos->y += speed.y;
        m_pPos->z += speed.z;
    }
}

void cObjBase::addNullSpeed_Rotation(f32 rate) {
    if (!(Sys.m_Flag5e4[0] & 0x20000000)) {
        m_Rot.x += field_0x360.x * rate;
        m_Rot.y += field_0x360.y * rate;
        m_Rot.z += field_0x360.z * rate;
        Adjust_theta_vec(m_Rot);
    }
}

void cObjBase::addNullSpeedDir(f32 angY, f32 rate) {
    if (!(Sys.m_Flag5e4[0] & 0x20000000)) {
        cVec speed;
        speed.x = field_0x330.x * m_Scale.x * rate;
        speed.y = field_0x330.y * m_Scale.y * rate;
        speed.z = field_0x330.z * m_Scale.z * rate;
        VecRotVec(speed, speed, cVec(0.0f, angY, 0.0f), 4);
        m_pPos->x += speed.x;
        m_pPos->y += speed.y;
        m_pPos->z += speed.z;
    }
}

void cObjBase::SetSeqEffect() {
    tagEFF_PARAM param;
    param.field_0x40 = m_Scale.y;
    for (u32 i = 0; i < field_0x3ae; i++) {
        if ((m_SeqEff[i].m_Flag & OBJ_SEQ_EFFECT::FLAG_4) && field_0x436) {
            continue;
        }
        eEffDataType type = (eEffDataType)m_SeqEff[i].m_DataType;
        eEffId id = (eEffId)m_SeqEff[i].m_Id;
        int parts = m_SeqEff[i].m_PartsNo;
        int no = m_SeqEff[i].m_No;
        if (m_SeqEff[i].m_Flag & OBJ_SEQ_EFFECT::FLAG_KILL) {
            KillEffect((m_SeqEff[i].m_Flag & OBJ_SEQ_EFFECT::FLAG_PARENT) ? this : 0, no, eEspEraseMode_2);
        } else {
            cObj *pParent = (m_SeqEff[i].m_Flag & OBJ_SEQ_EFFECT::FLAG_PARENT) ? this : 0;
            if (parts == 0xFF) {
                if (m_SeqEff[i].m_Flag & OBJ_SEQ_EFFECT::FLAG_POS) {
                    SetEffectPos(type, id, 0, *m_pPos, 1.0f, -1);
                } else if (field_0x434 & 2) {
                    param.m_Flag |= tagEFF_PARAM::FLAG_LINKED_PARTS;
                    SetEffect(type, id, pParent, &param, no, pParent);
                } else {
                    SetEffect(type, id, pParent, &param, no, pParent);
                }
            } else {
                SetEffectParts(type, id, pParent, parts, 0.0f, 0.0f, 0.0f, 1.0f, no);
            }
        }
    }
}

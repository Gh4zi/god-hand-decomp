/* 99.75%, the lengths are equal. One thing is left, at 0xBD4 and 0xC04: in the arms for X and Y of FLAG_TRANS_RAND_.. the game sets $f12 and $f13 first and the address of m_RandSeed in the slot of the jal,
   ours the address first. In the arm for Z both do it like the game, because min and max die there (the scheduler takes the instruction that frees a register first): so in the game the `mov.s` of X and Y
   free something too, that is, min and max are copied once more in front of each call and the copy lives until the scheduling.
   Excluded: inline functions with values, references, another order of the arguments, the seed as a pointer or a reference, locals in each arm, min and max read anew in each arm, permute.py (6 minutes, 3200 versions).
   No difference with -mvu0-use-vf0-vf15 (99.75%). Tried besides, none better: the test inside the inline function (by value, by reference, with `this`), a struct of min and max, min and max shared with the rotation,
   set again in each arm, `do { } while (0)` around the arm (99.68%), the arms nested.
   Solved: the constant 1 in $s6 comes from an inline function with `if (..) { return 1; } return 0;` around the FIRST test of FLAG2_ORBIT only (not the second);
   `if (no >= 0 && no < cols * rows) { picNo = no; }` with the member itself gives the registers of the picture number. */
#include <new>
#include <string.h>
#include "espEmitter.h"
#include "include_asm.h"
#include "fpu.h"
#include "moji.h"
#include "libvu0.h"
#include "rnd.h"

enum {
    EMITTER_NUM = 0x100
};

struct EMITTER_BUF {
    u8 data[0x260]; /* the largest class of an emitter has room in it */
} __attribute__((aligned(16)));

/* the memory of all emitters, and a bit for each: it is there; it is removed; it was removed one frame ago */
extern EMITTER_BUF g_EmitterBuf[EMITTER_NUM];
extern u32 g_EmitterUsed[EMITTER_NUM / 32];
extern u32 g_EmitterKill[EMITTER_NUM / 32];
extern u32 g_EmitterKillOld[EMITTER_NUM / 32];

inline int getBit(int flag, int no) { return (flag >> no) & 1; }

inline espEmitter *getEmitter(int no) { return (espEmitter *)&g_EmitterBuf[no]; }

template <class T>
T *createEmitter(void *pBuf) {
    return new (pBuf) T;
}

inline espEmitter *createEmitter(void *pBuf, u8 id) {
    espEmitter *pEmitter;
    switch (id) {
    case 0:
        pEmitter = createEmitter<espEmitter>(pBuf);
        break;
    case 1:
        pEmitter = createEmitter<espEmitter01>(pBuf);
        break;
    case 2:
        pEmitter = createEmitter<espEmitter02>(pBuf);
        break;
    case 3:
        pEmitter = createEmitter<espEmitter03>(pBuf);
        break;
    default:
        pEmitter = createEmitter<espEmitter>(pBuf);
        break;
    }
    pEmitter->m_Id = id;
    return pEmitter;
}

inline int isFlagSet(u32 f, u32 b) { if (f & b) { return 1; } return 0; }
void espBase::init(cNode *pParent, EST_DATA *pEst, tagEFF_PARAM *pParam, int effId, cObj *pObj, cObj *pOwner, int ownerId, int paramFlag, int dataType,
                   int emitterFlag, u32 seed, u16 endFrame) {
    int isMirror = isFlagOn(pParam->m_Flag, 0x80);
    m_RandSeed = seed;
    m_EffId = effId;
    m_pOwner = pOwner;
    m_pObj = pObj;
    m_OwnerId = ownerId;
    m_pControl = pParam->m_pControl;
    int partsNo = pEst->m_PartsNo;
    if (pParam->m_PartsNo >= -3) {
        if (pParam->m_PartsNo != -1) {
            partsNo = pParam->m_PartsNo;
        }
    }
    if (partsNo != -4) {
        setParent(pParent);
    }
    m_ParamFlag = paramFlag;
    m_EndFrame = endFrame;
    m_pEst = pEst;
    field_0x101 = pEst->field_0x12a;
    int tim2 = EspSys.getEffT32Addr((eEffDataType)pEst->m_Tim2Type, pEst->m_Tim2No);
    if (tim2 == 0) {
        tim2 = EspSys.getEffT32Addr(eEffDataType_0, 0xFF);
    }
    m_pTim2 = (void *)tim2;
    if (pEst->m_Flag2 & EST_DATA::FLAG2_SUB_TIM2) {
        tim2 = EspSys.getEffT32Addr((eEffDataType)m_pEst->m_Tim2Type, m_pEst->m_Tim2SubNo);
    }
    m_pTim2Sub = (void *)tim2;
    m_DataType = dataType;
    setPat(pEst->m_PatCols, pEst->m_PatRows);
    setPivot(pEst->m_PivotX, pEst->m_PivotY);
    if ((pEst->m_Flag & EST_DATA::FLAG_2D) || pEst->m_PartsNo == -4) {
        m_Flag &= ~FLAG_HIDE;
        m_pObj = 0;
        m_Flag &= ~FLAG_DEPTH;
    } else {
        m_WidthRate = pEst->m_WidthRate;
        setCameraRot(pEst->m_Flag & EST_DATA::FLAG_NO_CAMERA_ROT);
        setKeepRot(pEst->m_Flag & EST_DATA::FLAG_KEEP_ROT);
        setFaceCamera(pEst->m_Flag & EST_DATA::FLAG_FACE_CAMERA);
        m_Flag |= FLAG_DEPTH;
    }
    setDetachedPos(isFlagOn(pEst->m_Flag, EST_DATA::FLAG_DETACHED_POS));
    setNoDepthWrite(flagTest(pEst->m_Flag, 3));
    setBit1000(pEst->m_Flag & EST_DATA::FLAG_BIT_1000);
    setStayPat(pEst->m_Flag2 & EST_DATA::FLAG2_STAY_PAT);
    setLoopPat(pEst->m_Flag2 & EST_DATA::FLAG2_LOOP_PAT);
    setBit200(pEst->m_Flag2 & EST_DATA::FLAG2_BIT_200);
    if (!(pEst->m_Flag2 & EST_DATA::FLAG2_OWN_SPEED)) {
        setSpeedRate(emitterFlag & espEmitter::FLAG_SPEED_RATE);
    }
    if (pParam->m_Flag & tagEFF_PARAM::FLAG_NO_SPEED_RATE) {
        m_Flag &= ~FLAG_SPEED_RATE;
    }
    setOwnAlpha(pEst->m_Flag2 & EST_DATA::FLAG2_OWN_ALPHA);
    bool isFlip;
    if (pEst->m_Flag & EST_DATA::FLAG_FLIP_S_RAND) {
        isFlip = irand(&m_RandSeed) & 1;
    } else {
        isFlip = pEst->checkFlag(EST_DATA::FLAG_FLIP_S);
    }
    setFlipS(isFlip);
    if (pEst->m_Flag & EST_DATA::FLAG_FLIP_T_RAND) {
        isFlip = irand(&m_RandSeed) & 1;
    } else {
        isFlip = pEst->checkFlag(EST_DATA::FLAG_FLIP_T);
    }
    setFlipT(isFlip);
    setDetachFrame(pEst->m_DetachFrame);
    setPic(pEst->m_Flag & EST_DATA::FLAG_PIC);
    setPicLoop(pEst->m_Flag & EST_DATA::FLAG_PIC_LOOP);
    setPicFrame(pEst->m_PicFrame);
    int picNo = 0;
    if (pEst->m_Flag & EST_DATA::FLAG_PIC_RAND) {
        picNo = irand(&m_RandSeed) % (u32)(pEst->m_PatCols * pEst->m_PatRows);
    } else {
        if (pEst->m_PatPicNo >= 0 && pEst->m_PatPicNo < pEst->m_PatCols * pEst->m_PatRows) {
            picNo = pEst->m_PatPicNo;
        }
    }
    m_PatPicNo = picNo;
    int picNum = pEst->m_PicNum;
    if (picNum > 0) {
        m_PicNum = picNum;
    } else {
        m_PicNum = pEst->m_PatCols * pEst->m_PatRows;
    }
    s16 patNum;
    if (pParam->field_0x44) {
        patNum = pParam->field_0x44;
    } else {
        patNum = pEst->m_PatNum;
    }
    m_PatNum = patNum;
    if (patNum == 0) {
        m_PatNum = -1;
    }
    m_ScaleType = pEst->m_ScaleType;
    if (m_ScaleType == SCALE_TYPE_SWING) {
        m_ScaleSwing.scale[0] = pEst->m_Scale[0] + pEst->m_ScaleAdd[0] * fRand1_1(&m_RandSeed);
        m_ScaleSwing.scale[1] = pEst->m_Scale[1] + pEst->m_ScaleAdd[1] * fRand1_1(&m_RandSeed);
        m_ScaleSwing.add[0] = pEst->m_ScaleSwing.add[0];
        m_ScaleSwing.add[1] = pEst->m_ScaleSwing.add[1];
        m_ScaleSwing.addKeep[0] = pEst->m_ScaleSwing.addKeep[0];
        m_ScaleSwing.addKeep[1] = pEst->m_ScaleSwing.addKeep[1];
        m_ScaleSwing.swing[0] = pEst->m_ScaleSwing.swing[0];
        m_ScaleSwing.swing[1] = pEst->m_ScaleSwing.swing[1];
        m_ScaleSwing.swingSpeed[0] = pEst->m_ScaleSwing.swingSpeed[0];
        m_ScaleSwing.swingSpeed[1] = pEst->m_ScaleSwing.swingSpeed[1];
        m_ScaleSwing.swingAng[0] = 0;
        m_ScaleSwing.swingAng[1] = 0;
        if (pParam->field_0x40 != 1.0f) {
            m_ScaleSwing.scale[0] *= pParam->field_0x40;
            m_ScaleSwing.scale[1] *= pParam->field_0x40;
            m_ScaleSwing.add[0] *= pParam->field_0x40;
            m_ScaleSwing.add[1] *= pParam->field_0x40;
            m_ScaleSwing.swing[0] = (int)(m_ScaleSwing.swing[0] * pParam->field_0x40);
            m_ScaleSwing.swing[1] = (int)(m_ScaleSwing.swing[1] * pParam->field_0x40);
        }
        if (isFlagOn(pEst->m_Flag, EST_DATA::FLAG_SQUARE)) {
            m_ScaleSwing.scale[1] = m_ScaleSwing.scale[0];
        }
        cVec scale(m_ScaleSwing.scale[0], m_ScaleSwing.scale[1], 1.0f);
        if (scale.x == 0.0f && scale.y == 0.0f) {
            scale.y = scale.x = 0.00001f;
        }
        setLocalScale(scale);
    } else {
        cVec scale(pEst->m_Scale[0], pEst->m_Scale[1], 1.0f);
        if (m_ScaleType == SCALE_TYPE_KEY || (pEst->m_Flag & EST_DATA::FLAG_SCALE_KEY)) {
            scale.x *= pEst->m_ScaleKey[0].value;
            scale.y *= pEst->m_ScaleKey[0].value;
            if (isFlagOn(pEst->m_Flag, EST_DATA::FLAG_SQUARE)) {
                scale.y = scale.x;
            }
        } else {
            scale *= pParam->field_0x40;
            f32 addX = pEst->m_ScaleAdd[0] * scale.x;
            f32 limitX = pEst->m_ScaleLimit.limit[0] * scale.x;
            f32 addY;
            f32 limitY;
            scale.x *= frand(&m_RandSeed, pEst->m_ScaleLimit.randX[0], pEst->m_ScaleLimit.randX[1]);
            if (isFlagOn(pEst->m_Flag, EST_DATA::FLAG_SQUARE)) {
                addY = limitY = addX;
                scale.y = scale.x;
            } else {
                addY = pEst->m_ScaleAdd[1] * scale.y;
                limitY = pEst->m_ScaleLimit.limit[1] * scale.y;
                scale.y *= frand(&m_RandSeed, pEst->m_ScaleLimit.randY[0], pEst->m_ScaleLimit.randY[1]);
            }
            setScaleAdd(addX, addY);
            setScaleLimit(limitX, limitY);
        }
        if (scale.x == 0.0f && scale.y == 0.0f) {
            scale.y = scale.x = 0.00001f;
        }
        scale.z = 1.0f;
        setLocalScale(scale);
        if (m_ScaleType == SCALE_TYPE_KEY || (pEst->m_Flag & EST_DATA::FLAG_SCALE_KEY)) {
            m_Flag |= FLAG_SCALE_KEY;
            m_ScaleKey.key[0] = pEst->m_ScaleKey[0];
            m_ScaleKey.key[1] = pEst->m_ScaleKey[1];
            m_ScaleKey.key[2] = pEst->m_ScaleKey[2];
            m_ScaleKey.key[3] = pEst->m_ScaleKey[3];
            f32 randX = pEst->m_ScaleAdd[0] * fRand1_1(&m_RandSeed);
            f32 randY = pEst->m_ScaleAdd[1] * fRand1_1(&m_RandSeed);
            m_ScaleKey.x = (pEst->m_Scale[0] + randX) * pParam->field_0x40;
            m_ScaleKey.y = (pEst->m_Scale[1] + randY) * pParam->field_0x40;
            if (isFlagOn(pEst->m_Flag, EST_DATA::FLAG_SQUARE)) {
                m_ScaleKey.y = m_ScaleKey.x;
            }
        }
    }

    cVec rot(pEst->m_Rot[0], pEst->m_Rot[1], pEst->m_Rot[2]);
    if (pEst->m_RotType == 0) {
        f32 add = frand(&m_RandSeed, pEst->m_RotRand[0], pEst->m_RotRand[1]);
        if (flagTest(pEst->m_Flag, 6)) {
            rot.x += add;
        }
        if (flagTest(pEst->m_Flag, 5)) {
            rot.y += add;
        }
        if (flagTest(pEst->m_Flag, 4)) {
            rot.z += add;
        }
        if (!isMirror) {
            setRotSpeed(cVec(pEst->m_RotSpeed[0], pEst->m_RotSpeed[1], pEst->m_RotSpeed[2]));
        } else {
            setRotSpeed(cVec(pEst->m_RotSpeed[0], -pEst->m_RotSpeed[1], -pEst->m_RotSpeed[2]));
        }
    } else if (pEst->m_RotType == 1) {
        cVec speed(pEst->m_RotSpeed[0], pEst->m_RotSpeed[1], pEst->m_RotSpeed[2]);
        rot.x += fRand1_1(&m_RandSeed) * pEst->m_RotRand[0];
        rot.y += fRand1_1(&m_RandSeed) * pEst->m_RotRand[1];
        rot.z += fRand1_1(&m_RandSeed) * pEst->m_RotRand[2];
        speed.x += fRand1_1(&m_RandSeed) * pEst->m_RotSpeedRand[0];
        speed.y += fRand1_1(&m_RandSeed) * pEst->m_RotSpeedRand[1];
        speed.z += fRand1_1(&m_RandSeed) * pEst->m_RotSpeedRand[2];
        if (isMirror) {
            speed.y = -speed.y;
            speed.z = -speed.z;
        }
        setRotSpeed(speed);
    }
    if (isMirror) {
        rot.y = -rot.y;
        rot.z = -rot.z;
    }
    setLocalRotation(rot);

    cVec trans(pEst->m_Trans[0], pEst->m_Trans[1], pEst->m_Trans[2]);
    if (pEst->m_TransType == 0) {
        f32 min = pEst->m_TransRand[0];
        f32 max = pEst->m_TransRand[1];
        if (pEst->m_Flag & EST_DATA::FLAG_TRANS_RAND_X) {
            trans.x += frand(&m_RandSeed, min, max);
        }
        if (pEst->m_Flag & EST_DATA::FLAG_TRANS_RAND_Y) {
            trans.y += frand(&m_RandSeed, min, max);
        }
        if (pEst->m_Flag & EST_DATA::FLAG_TRANS_RAND_Z) {
            trans.z += frand(&m_RandSeed, min, max);
        }
    } else if (pEst->m_TransType == 1) {
        trans.x += fRand1_1(&m_RandSeed) * pEst->m_TransRand[0];
        trans.y += fRand1_1(&m_RandSeed) * pEst->m_TransRand[1];
        trans.z += fRand1_1(&m_RandSeed) * pEst->m_TransRand[2];
    }
    if (partsNo == -4) {
        if (!(pEst->m_Flag2 & EST_DATA::FLAG2_SCREEN_POS)) {
            trans += pParam->m_Trans;
            trans.x -= 256.0f;
            trans.y -= 224.0f;
        }
        trans *= 1.0f / pParam->field_0x40;
    }
    if (isFlagSet(pEst->m_Flag2, EST_DATA::FLAG2_ORBIT)) {
        m_OrbitAng[0] = m_OrbitAng[1] = m_OrbitAng[2] = (pEst->m_OrbitAng + pEst->m_OrbitAngRand * fRand1_1(&m_RandSeed)) * (PI / 100.0f);
        m_OrbitScale = pEst->m_OrbitScaleRand * 0.01f * fRand1_1(&m_RandSeed) + 1.0f;
        m_OrbitSpeedRate = pEst->m_OrbitSpeedRand * 0.0001f * fRand1_1(&m_RandSeed) + 0.01f;
        m_OrbitSpeedRate *= pEst->m_OrbitSpeedRate;
    }
    if (pParam->field_0x40 != 1.0f) {
        trans *= pParam->field_0x40;
        m_OrbitScale *= pParam->field_0x40;
    }
    if (isMirror) {
        trans.x = -trans.x;
        m_OrbitScale = -m_OrbitScale;
    }
    if (pEst->m_Flag2 & EST_DATA::FLAG2_ORBIT) {
        trans.x += pEst->m_OrbitSize[0] * capVu0Sin(m_OrbitAng[0]) * m_OrbitScale;
        trans.y += pEst->m_OrbitSize[1] * capVu0Cos(m_OrbitAng[1]) * m_OrbitScale;
        trans.z += pEst->m_OrbitSize[2] * capVu0Cos(m_OrbitAng[2]) * m_OrbitScale;
    }
    setLocalTranslation(trans);

    cVec speed;
    field_0x141 = pEst->m_SpeedType;
    if (field_0x141 >= 2) {
        field_0x141 = 0;
    }
    if (field_0x141 == 0) {
        speed = cVec(pEst->m_SpeedDir.dir[0], pEst->m_SpeedDir.dir[1], pEst->m_SpeedDir.dir[2]);
        speed = speed.normalize();
        f32 dirRand = pEst->m_SpeedDir.dirRand;
        if (pEst->m_Flag & EST_DATA::FLAG_DIR_RAND_X) {
            speed.x += fRand1_1(&m_RandSeed) * dirRand;
        }
        if (pEst->m_Flag & EST_DATA::FLAG_DIR_RAND_Y) {
            speed.y += fRand1_1(&m_RandSeed) * dirRand;
        }
        if (pEst->m_Flag & EST_DATA::FLAG_DIR_RAND_Z) {
            speed.z += fRand1_1(&m_RandSeed) * dirRand;
        }
        speed = speed.normalize() * (pEst->m_SpeedDir.speed + pEst->m_SpeedDir.speedRand * fRand1_1(&m_RandSeed)) * pParam->field_0x40;
        if (isMirror) {
            speed.x = -speed.x;
        }
        setSpeed(speed);
        m_SpeedKeep = pEst->m_SpeedDir.keep;
        m_Accel[1] = pEst->m_SpeedDir.gravity * pParam->field_0x40;
    } else if (field_0x141 == 1) {
        f32 randX = fRand1_1(&m_RandSeed);
        f32 randY = fRand1_1(&m_RandSeed);
        f32 randZ = fRand1_1(&m_RandSeed);
        speed.set((pEst->m_SpeedAxis.speed[0] + pEst->m_SpeedAxis.randX * randX) * pParam->field_0x40,
                   (pEst->m_SpeedAxis.speed[1] + pEst->m_SpeedAxis.randY * randY) * pParam->field_0x40,
                   (pEst->m_SpeedAxis.speed[2] + pEst->m_SpeedAxis.randZ * randZ) * pParam->field_0x40);
        if (isMirror) {
            speed.x = -speed.x;
        }
        setSpeed(speed);
        m_SpeedKeep = pEst->m_SpeedAxis.keep;
        if (!isMirror) {
            m_Accel[0] = pEst->m_SpeedAxis.accel[0] * pParam->field_0x40;
        } else {
            m_Accel[0] = -(pEst->m_SpeedAxis.accel[0] * pParam->field_0x40);
        }
        m_Accel[1] = pEst->m_SpeedAxis.accel[1] * pParam->field_0x40;
        m_Accel[2] = pEst->m_SpeedAxis.accel[2] * pParam->field_0x40;
    }

    m_ColorType = pEst->m_ColorType;
    {
        ESP_COLOR color(1.0f, 1.0f, 1.0f, 1.0f);
        switch (m_ColorType) {
        case COLOR_TYPE_KEY:
            color.a = pEst->m_ColorKey.alpha[0].value;
            color.r = pEst->m_ColorKey.color[0].r;
            color.g = pEst->m_ColorKey.color[0].g;
            color.b = pEst->m_ColorKey.color[0].b;
            break;
        case COLOR_TYPE_FADE:
            color.a = pEst->m_ColorFade.color[3];
            color.r = pEst->m_ColorFade.color[0];
            color.g = pEst->m_ColorFade.color[1];
            color.b = pEst->m_ColorFade.color[2];
            break;
        }
        if (pParam->m_Color.r != 1.0f || pParam->m_Color.g != 1.0f || pParam->m_Color.b != 1.0f || pParam->m_Color.a != 1.0f) {
            switch (m_ColorType) {
            case COLOR_TYPE_KEY:
            case COLOR_TYPE_FADE:
                m_ColorFlag |= 1;
                m_Tint[0] = (int)(pParam->m_Color.r * 255.0f);
                m_Tint[1] = (int)(pParam->m_Color.g * 255.0f);
                m_Tint[2] = (int)(pParam->m_Color.b * 255.0f);
                m_Tint[3] = (int)(pParam->m_Color.a * 255.0f);
                break;
            }
        }
        if (pEst->m_Flag2 & EST_DATA::FLAG2_COLOR_START_RAND) {
            m_ColorStart = (int)(fRand0_1(&m_RandSeed) * 255.0f);
        }
        if (m_ColorType == COLOR_TYPE_KEY) {
            f32 rate = pEst->m_ColorRand;
            f32 r = fRand0_1(&m_RandSeed);
            f32 g = fRand0_1(&m_RandSeed);
            f32 b = fRand0_1(&m_RandSeed);
            ESP_COLOR other(r, g, b, color.a);
            color = other * rate + color * (1.0f - rate);
            field_0x208 = rate;
            m_BaseColor = color;
            m_Color = color;
        } else {
            field_0x208 = 0.0f;
            m_Color = color;
        }
        switch (m_ColorType) {
        case COLOR_TYPE_KEY:
            m_ColorKey.alpha[0] = pEst->m_ColorKey.alpha[0];
            m_ColorKey.alpha[1] = pEst->m_ColorKey.alpha[1];
            m_ColorKey.alpha[2] = pEst->m_ColorKey.alpha[2];
            m_ColorKey.alpha[3] = pEst->m_ColorKey.alpha[3];
            m_ColorKey.color[0] = pEst->m_ColorKey.color[0];
            m_ColorKey.color[0].r = color.r;
            m_ColorKey.color[0].g = color.g;
            m_ColorKey.color[0].b = color.b;
            m_ColorKey.color[1] = pEst->m_ColorKey.color[1];
            m_ColorKey.color[2] = pEst->m_ColorKey.color[2];
            m_ColorKey.color[3] = pEst->m_ColorKey.color[3];
            break;
        case COLOR_TYPE_FADE:
            m_ColorFade.color[0] = pEst->m_ColorFade.color[0];
            m_ColorFade.color[1] = pEst->m_ColorFade.color[1];
            m_ColorFade.color[2] = pEst->m_ColorFade.color[2];
            m_ColorFade.color[3] = pEst->m_ColorFade.color[3];
            m_ColorFade.keep[0] = pEst->m_ColorFade.keep[0];
            m_ColorFade.keep[1] = pEst->m_ColorFade.keep[1];
            m_ColorFade.keep[2] = pEst->m_ColorFade.keep[2];
            m_ColorFade.keep[3] = pEst->m_ColorFade.keep[3];
            m_ColorFade.field_0x1b8[0] = pEst->m_ColorFade.field_0xe4[0];
            m_ColorFade.field_0x1b8[1] = pEst->m_ColorFade.field_0xe4[1];
            m_ColorFade.field_0x1b8[2] = pEst->m_ColorFade.field_0xe4[2];
            m_ColorFade.field_0x1b8[3] = pEst->m_ColorFade.field_0xe4[3];
            break;
        }
    }
    m_BlendId = pEst->m_BlendId;
    m_NearFade = pEst->m_NearFade;
    m_FadeWidth = pEst->m_FadeWidth;
    m_FarFade = pEst->m_FarFade;
    m_DepthOffset = -pEst->m_DepthOffset;
    if ((pEst->m_Flag & EST_DATA::FLAG_ROT_SPEED_RAND) && fRand1_1(&m_RandSeed) > 0.0f) {
        cVec speed(m_RotSpeed[0], m_RotSpeed[1], m_RotSpeed[2]);
        speed *= -1.0f;
        setRotSpeed(speed);
    }
    if (pEst->checkFlag2(EST_DATA::FLAG2_END_WITH_STATE2) || pEst->checkFlag2(EST_DATA::FLAG2_END_WITH_STATE)) {
        if (m_pObj) {
            m_StartRno0 = m_pObj->m_Rno0;
            m_StartRno1 = m_pObj->m_Rno1;
        }
    }
}


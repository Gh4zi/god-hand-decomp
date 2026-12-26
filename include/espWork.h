#ifndef ESPWORK_H
#define ESPWORK_H

#include "types.h"
#include "cNode.h"
#include "cObj.h"
#include "Sys.h"
#include "bit.h"
#include "espSys.h"
#include "libvu0.h"
#include "packet.h"
#include "vec.h"

/* bit: its value, not its number. GUESS: the name */
inline bool isFlagOn(u32 flag, u32 bit) { return (flag & bit) != 0; }

/* One effect of the effect data. The rest of it is read by the class of the effect. */
struct EST_DATA
{
    enum eFlag
    {
        FLAG_SQUARE = 0x8000 /* as high as wide */
    };

    enum eFlag2
    {
        FLAG2_NOT_IN_AREA = 0x400,    /* only drawn while the player is not in the area for it, espSys::m_IsInArea */
        FLAG2_ONLY_IN_AREA = 0x800,   /* only drawn while the player is in it */
        FLAG2_1000 = 0x1000,          /* GUESS: also the alpha of the picture is drawn */
        FLAG2_OWN_SPEED = 0x2000,     /* espSys::m_SpeedRate does not count */
        FLAG2_ORBIT_DRIFT = 0x100000, /* the circle stays where it was left */
        FLAG2_ORBIT = 0x200000,       /* it moves on a circle around its path */
        FLAG2_SUB_TIM2 = 0x8000000,   /* the second picture has its own texture, m_Tim2SubNo */
        FLAG2_SUB_ALPHA = 0x10000000, /* its alpha does not depend on the first one */
        FLAG2_SUB_COLOR = 0x20000000, /* its colour does not depend on the first one */
        FLAG2_SUB_BEHIND = 0x40000000, /* it is drawn before the first one */
        FLAG2_SUB = 0x80000000        /* there is a second picture around the first one, for example a glow */
    };

    u32 m_Flag;              /* 0x000 */
    int m_Flag2;             /* 0x004 */
    f32 field_0x08;          /* 0x008 */
    u8 field_0x0c[0x4];      /* 0x00C */
    f32 field_0x10;          /* 0x010 */
    f32 field_0x14;          /* 0x014 */
    u8 field_0x18[0x64];     /* 0x018 */
    f32 m_Trans[3];          /* 0x07C */
    u8 field_0x88[0x36];     /* 0x088 */
    s8 m_PartsNo;            /* 0x0BE -1: the object itself, -4: no parent */
    u8 field_0xbf[0x69];     /* 0x0BF */
    u8 m_EmitterId;          /* 0x128 */
    u8 field_0x129;          /* 0x129 */
    u8 field_0x12a;          /* 0x12A */
    u8 field_0x12b;          /* 0x12B */
    u8 field_0x12c;          /* 0x12C */
    u8 field_0x12d;          /* 0x12D */
    u8 m_Tim2No;             /* 0x12E */
    u8 field_0x12f[0x4];     /* 0x12F */
    u8 m_EspId;              /* 0x133 eEspId */
    u8 field_0x134[0x2];     /* 0x134 */
    u8 m_Group;              /* 0x136 */
    u8 field_0x137[0x5];     /* 0x137 */
    f32 m_ParamF[12];        /* 0x13C the parameters: what they mean is up to the class of the effect */
    int m_ParamI[8];         /* 0x16C */
    s8 m_ParamB[16];         /* 0x18C some classes read them as u8 */
    u8 field_0x19c[0xF0];    /* 0x19C */
    s16 m_Tim2Type;          /* 0x28C eEffDataType */
    u8 m_IsSameRand;         /* 0x28E */
    u8 field_0x28f[0x4];     /* 0x28F */
    u8 field_0x293;          /* 0x293 */
    u8 m_SubFlick;           /* 0x294 how much the size of the second picture changes */
    u8 m_SubFlickSpeed;      /* 0x295 0: not at all */
    u8 m_SubBlendId;         /* 0x296 m_BlendId of the second picture */
    u8 m_Tim2SubNo;          /* 0x297 */
    u8 m_SubColor[4];        /* 0x298 its colour and alpha; alpha 0 stands for 255 */
    f32 m_SubScale;          /* 0x29C so much larger it is, in twentieths */
    u32 m_EventObjId;        /* 0x2A0 for getEventObjPtr */
    /* FLAG2_ORBIT. GUESS: all names */
    f32 m_OrbitSize[3];      /* 0x2A4 */
    s8 m_OrbitSpeed[3];      /* 0x2B0 */
    u8 field_0x2b3;          /* 0x2B3 */
    s8 m_OrbitSpeedGrow;     /* 0x2B4 in thousandths, like the two below */
    s8 m_OrbitGrow;          /* 0x2B5 */
    s16 m_OrbitAdd;          /* 0x2B6 */
    u8 field_0x2b8[0x8];     /* 0x2B8 */
    u32 m_FadeStart;         /* 0x2C0 COLOR_TYPE_FADE: until this picture it comes, */
    u32 m_FadeStay;          /* 0x2C4 so long it stays, then it goes */
    u8 field_0x2c8[0x28];    /* 0x2C8 */
    /* size 0x2F0 */
};

enum eEspId
{
    eEspId_0
};

class cObj;
struct tagEFF_PARAM;
struct PACKET_REG;
struct ESP_CONTROL;

/* With this the owner of an effect changes it while it is there. GUESS: all names */
struct ESP_CONTROL
{
    int isValid(); /* 1: m_Magic is right */

    u32 m_Magic;         /* 0x00 0xCDCDCDCD */
    f32 m_Scale;         /* 0x04 only with bit 0 of m_Flag */
    f32 m_Alpha;         /* 0x08 only with bit 1 of m_Flag */
    cObj *m_pObj;        /* 0x0C */
    int m_Flag;          /* 0x10 */
};

/* A value at a time; time: 0 to 1, the part of m_PatNum. GUESS: the names of both */
struct ESP_KEY
{
    f32 time;
    f32 value;
};

struct ESP_COLOR_KEY
{
    f32 time;
    f32 r;
    f32 g;
    f32 b;
};

class espWork : public cNode
{
public:
    espWork();
    virtual ~espWork();
    virtual int setup(tagEFF_PARAM *pParam); /* 0: it is not made */
    virtual void Move();
    virtual void update();
    virtual void Trans();
    virtual void vanish(int frame); /* gets fainter and is gone after so many frames */
    virtual void setEndFrame(int frame, int mode);
    void kill();
    /* size 0x100 */
};

/* one frame on, by espSys::m_SpeedRate and cSys::m_SpeedRate, in steps of a hundredth. GUESS: the name */
void addFrameRate(f32 *pCount);

/* in a function of espBase: it moves slower or faster with the speed of the game. GUESS: the name */
#define ESP_IS_SCALED ((!(m_pEst->m_Flag2 & EST_DATA::FLAG2_OWN_SPEED) && isFlagOn(m_Flag, FLAG_SPEED_RATE)) || bitCkTop(Sys.m_Flag5e4, cSys::FLAG5E4_SLOW))

class espBase : public espWork
{
public:
    enum eFlag
    {
        FLAG_SPEED_RATE = 0x100,   /* the bit FLAG_NO_SPEED_RATE */
        FLAG_LOOP_PAT = 0x400,     /* m_PatNo begins again at 0 */
        FLAG_STAY_PAT = 0x800,     /* m_PatNo stays at the last one */
        FLAG_DETACHED = 0x8000,    /* has left its parent */
        FLAG_DETACHED_POS = 0x100000, /* GUESS: the name; m_Speed is not turned when it leaves its parent */
        FLAG_SCALE_KEY = 0x400000,    /* like SCALE_TYPE_KEY */
        FLAG_STOP = 0x10000,       /* does not move */
        FLAG_HIDE = 0x800000,      /* is not drawn */
        FLAG_DEPTH = 0x1000000,    /* GUESS: a strip without it lies in front of everything */
        FLAG_PIC_LOOP = 0x2000000, /* the pictures begin again */
        FLAG_PIC = 0x4000000,      /* the picture in the texture changes */
        FLAG_FLIP_T = 0x8000000,   /* the picture of a strip lies the other way round */
        FLAG_FLIP_S = 0x10000000,
        FLAG_FACE_CAMERA = 0x20000000,  /* with the two below: always faces the camera. GUESS: the names of this one and the last one */
        FLAG_KEEP_ROT = 0x40000000,     /* keeps its own rotation when it leaves its parent */
        FLAG_CAMERA_ROT = (int)0x80000000 /* turns with the camera */
    };

    enum
    {
        FLAG_OWN_ALPHA = 7,    /* does not fade with its object */
        FLAG_NO_SPEED_RATE = 8 /* number of a bit in m_Flag: moves with espSys::m_SpeedRate, see scaleSpeed */
    };

    enum eScaleType
    {
        SCALE_TYPE_ADD,
        SCALE_TYPE_KEY,
        SCALE_TYPE_SWING
    };

    enum eColorType
    {
        COLOR_TYPE_KEY,
        COLOR_TYPE_FADE
    };

    espBase();
    virtual ~espBase();
    virtual void Move();
    virtual int setup(tagEFF_PARAM *pParam); /* 0: it is not made */
    virtual void update();
    virtual void Trans();
    virtual void vanish(int frame); /* gets fainter and is gone after so many frames */
    virtual void setEndFrame(int frame, int mode);
    virtual void vfunc_08();
    virtual int stepPattern(); /* 1: it has ended */
    virtual void leaveParent(); /* return type ? */
    /* GUESS: the names of the five */
    virtual void stepPic();
    virtual void stepScale();
    virtual void stepRot();
    virtual void stepPos();
    virtual void stepSpeed(); /* m_SpeedKeep */
    virtual void draw(); /* return type ? */

    int calcCorner(sceVu0IVECTOR *pCorner);     /* the four corners on the screen and g_EspCornerQ; returns the depth, below 0: not to be seen. GUESS: the names of both */
    int calcCornerFlat(sceVu0IVECTOR *pCorner); /* the same without the camera: the place is one on the screen */
    void addOt(int z, void *pPacket, int unknown); /* puts a packet into the drawing list. GUESS: the name */
    void addOt(int z, void *pPacket, int unknown, int unknown2, int unknown3); /* the same for a picture that changes what is drawn so far */
    inline void setAlphaReg(PACKET_REG *pReg);            /* by m_BlendId */
    void step();      /* the work of one frame: the picture, the colour, the movement. GUESS: the name */
    int stepColor();  /* 1: it is gone now. GUESS: the name */
    int stepVanish(); /* 1: it is gone now */
    void detach();    /* leaves its parent at once. GUESS: the name */
    void killOf(cObj *pOwner, int ownerId);
    /* GUESS: the names of both */
    bool isControlled() {
        if (m_pControl) {
            if (!(m_pControl->m_pObj->m_ModelFlag & 0x80000000)) {
                if (m_pControl->isValid() == 1) {
                    return true;
                }
            } else {
                m_pControl = 0;
            }
        }
        return false;
    }
    bool isFlag(int no) { return bitTest(m_Flag, no); } /* GUESS: the name */
    int checkFlag(int flag) { return m_Flag & flag; } /* flag: a value of eFlag. GUESS: the name */
    /* a speed in the units of the usual speed -> the one of this frame. GUESS: the name */
    void scaleSpeed(cVec &speed) {
        if (ESP_IS_SCALED) {
            sceVu0ScaleVector(speed, (const cVec &)speed, EspSys.m_SpeedRate * Sys.m_SpeedRate);
        }
    }
    /* the size for m_PatCnt, between two keys. GUESS: the name */
    f32 getKeyScale() {
        for (u32 i = 0; i < 3; i++) {
            if ((int)(m_ScaleKey.key[i + 1].time * m_PatNum) >= (int)m_PatCnt) {
                f32 rate = (m_PatCnt / m_PatNum - m_ScaleKey.key[i].time) / (m_ScaleKey.key[i + 1].time - m_ScaleKey.key[i].time);
                return m_ScaleKey.key[i].value * (1.0f - rate) + m_ScaleKey.key[i + 1].value * rate;
            }
        }
        return 1.0f;
    }
    f32 getFadeRate() {
        f32 rate = 1.0f;
        if (m_VanishFrame) {
            rate = (f32)(m_VanishFrame - m_VanishCnt) / (f32)m_VanishFrame;
        }
        if (isControlled() == 1 && (m_pControl->m_Flag >> 1) & 1) {
            rate *= m_pControl->m_Alpha;
        }
        return rate;
    }

    u8 field_0x100[0x1];  /* 0x100 */
    s8 field_0x101;       /* 0x101 */
    u8 m_EspId;           /* 0x102 eEspId */
    s8 m_DetachFrame;     /* 0x103 at this m_PatNo it leaves its parent, below 0: never */
    int m_ParamFlag;      /* 0x104 tagEFF_PARAM::m_Flag */
    cObj *m_pOwner;       /* 0x108 with m_OwnerId for KillEffect */
    int m_OwnerId;        /* 0x10C */
    EST_DATA *m_pEst;     /* 0x110 */
    cObj *m_pObj;         /* 0x114 the object it belongs to, may be 0 */
    void *m_pTim2;        /* 0x118 */
    u32 m_Flag;           /* 0x11C */
    ESP_CONTROL *m_pControl; /* 0x120 may be 0 */
    f32 m_Speed[3];       /* 0x124 added to the place in each frame */
    f32 m_SpeedKeep;      /* 0x130 m_Speed is multiplied by it in each frame */
    f32 m_Accel[3];       /* 0x134 added to m_Speed in each frame */
    u8 m_ScaleType;       /* 0x140 eScaleType */
    u8 field_0x141;       /* 0x141 1: m_Accel turns with the parent, too */
    u8 field_0x142[0x2];  /* 0x142 */
    /* 0x144 how the size changes, x and y. GUESS: all names */
    union {
        struct {
            f32 add;   /* in each frame */
            f32 limit; /* 0: none */
        } m_ScaleAdd[2];        /* SCALE_TYPE_ADD */
        struct {
            f32 x;
            f32 y;
            ESP_KEY key[4];
        } m_ScaleKey;           /* SCALE_TYPE_KEY */
        struct {
            f32 scale[2];
            f32 add[2];
            f32 addKeep[2];     /* add is multiplied by it in each frame */
            s16 swing[2];       /* in hundredths */
            s16 swingSpeed[2];
            s16 swingAng[2];    /* 0x800: a full turn */
        } m_ScaleSwing;         /* SCALE_TYPE_SWING */
        u8 field_0x144[0x34];
    };
    f32 m_RotSpeed[3];    /* 0x178 */
    u8 field_0x184[0x1];  /* 0x184 */
    u8 m_ColorStart;      /* 0x185 the picture that the keys of the colour begin with */
    u8 m_ColorFlag;       /* 0x186 bit 0: m_Tint counts */
    u8 m_ColorType;       /* 0x187 eColorType */
    ESP_COLOR m_Color;    /* 0x188 */
    /* 0x198 how the colour changes. GUESS: all names */
    union {
        struct {
            ESP_KEY alpha[4]; /* 0x198 */
            ESP_COLOR_KEY color[4]; /* 0x1B8 */
        } m_ColorKey;           /* COLOR_TYPE_KEY */
        struct {
            u8 field_0x198[0xC]; /* 0x198 */
            f32 alpha;           /* 0x1A4 at the end of the time in which it comes */
            f32 keep[4];         /* 0x1A8 what is left after each frame */
            u8 field_0x1b8[0x10]; /* 0x1B8 */
            f32 sub[4];          /* 0x1C8 taken away in each frame */
        } m_ColorFade;          /* COLOR_TYPE_FADE */
    };
    ESP_COLOR m_BaseColor; /* 0x1F8 1 at first, like m_Color */
    f32 field_0x208;      /* 0x208 above 0: m_BaseColor stays */
    u8 m_Tint[4];         /* 0x20C */
    f32 m_WidthRate;      /* 0x210 the picture is so much wider than high */
    f32 m_PivotX;         /* 0x214 the point of the picture that lies at the place of the effect */
    f32 m_PivotY;         /* 0x218 */
    u8 field_0x21c[0x4];  /* 0x21C */
    u32 m_RandSeed;       /* 0x220 */
    u16 m_Frame;          /* 0x224 whole part of m_FrameCnt */
    u8 field_0x226[0x2];  /* 0x226 */
    f32 m_FrameCnt;       /* 0x228 */
    u16 m_EndFrame;       /* 0x22C 0: no end */
    s16 m_PatNo;          /* 0x22E picture that is shown, whole part of m_PatCnt */
    s16 m_OldPatNo;       /* 0x230 */
    u8 field_0x232[0x2];  /* 0x232 */
    f32 m_PatCnt;         /* 0x234 */
    s16 m_PatNum;         /* 0x238 0 or less: no end */
    s16 m_DataType;       /* 0x23A eEffDataType */
    u16 m_EffId;          /* 0x23C eEffId */
    u8 field_0x23e;       /* 0x23E ? */
    s8 m_PicFrame;        /* 0x23F so many frames each picture is shown */
    f32 m_PicCnt;         /* 0x240 */
    s8 m_PatPicNo;        /* 0x244 number of the picture in the texture */
    u8 m_PatCols;         /* 0x245 pictures beside each other in the texture */
    u8 m_PatRows;         /* 0x246 pictures below each other */
    u8 m_BlendId;         /* 0x247 how it is mixed with the picture */
    u8 field_0x248[0x1];  /* 0x248 */
    s8 m_PointNum;        /* 0x249 points of a strip (espStrip) */
    u8 m_NearFade;        /* 0x24A nearer than this (in 2 units of the depth list) it is not drawn, 0: always */
    u8 m_FadeWidth;       /* 0x24B so far before m_NearFade and m_FarFade it gets fainter */
    u8 m_VanishFrame;     /* 0x24C 0: does not vanish */
    u8 m_VanishCnt;       /* 0x24D whole part of m_VanishTimer */
    u8 field_0x24e[0x2];  /* 0x24E */
    f32 m_VanishTimer;    /* 0x250 */
    f32 m_DepthOffset;    /* 0x254 so far behind its place it is drawn */
    f32 m_SubFlickAng;    /* 0x258 */
    void *m_pTim2Sub;     /* 0x25C */
    /* the circle around its path, see EST_DATA::m_OrbitSize. GUESS: the names */
    f32 m_OrbitAng[3];    /* 0x260 */
    f32 m_OrbitScale;     /* 0x26C */
    f32 m_OrbitSpeedRate; /* 0x270 */
    u8 field_0x274[0x2];  /* 0x274 */
    u16 m_FarFade;        /* 0x276 farther than this it is not drawn, 0: always */
    u8 field_0x278[0x8];  /* 0x278 */
    cVec m_OrbitStep;     /* 0x280 how far it moves on the circle in one picture */
    cVec m_OrbitPos;      /* 0x290 the way on the circle since then */
    s8 m_PicNum;          /* 0x2A0 */
    u8 field_0x2a1;       /* 0x2A1 ? */
    /* size 0x2B0 or more */
};

/* Is a place on the screen? The place 0, 0, 0 of a matrix, its depth goes to *pZ; 0: yes, -1: no. GUESS: the names of both */
int calcDepth(const cMatrix &mtx, int *pZ);
/* also: so much farther away (*pOffset) it is when it is moved by offset away from the camera; pos: the place in the world */
int calcDepthOffset(const cMatrix &mtx, const cVec &pos, f32 offset, int *pZ, f32 *pOffset);

extern int g_iObjCnt; /* 0x3C3BB8 ? */
extern u16 *g_pEspGifTag; /* 0x61B7A0 the open GIF tag of a packet, or 0. GUESS: the names of both */
extern f32 g_EspCornerQ[4]; /* 0x61B7A8 1 / w of the four corners */

void InitEspWork();
espWork *PullEsp(eEspId);
espWork *PullEspLast(eEspId); /* the same from the end of the buffer. GUESS: the name */
void PushEsp(espWork *);
bool isEspUsed(espWork *); /* false also when it is about to be removed. GUESS: the name */
void MoveEsp();
void TransEsp();
void KillEventEsp();
/* GUESS: the names of the six */
void KillEspOf(cObj *pOwner, int ownerId);
void KillEspOfType(eEffDataType type);
void KillEspOfFlag(int flag); /* of tagEFF_PARAM::m_Flag */
void KillEsp(eEffDataType type, eEffId id);
void VanishEspOf(cObj *pOwner, int ownerId, u8 frame);
void VanishEsp(eEffDataType type, eEffId id, u8 frame, int mode); /* eEspEraseMode */
void EspAllKill();

/* GUESS: the name; a tag ends the packet of the one before it */
inline void closeGifTag() {
    if (g_pEspGifTag) {
        *g_pEspGifTag &= ~1;
    }
}

/* GUESS: the name; a parameter of EST_DATA that is 0 stands for the usual value */
inline f32 getParamOr(f32 param, f32 usual) {
    if (param == 0.0f) {
        return usual;
    }
    return param;
}

#endif

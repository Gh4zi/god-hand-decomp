#ifndef ESPSYS_H
#define ESPSYS_H

#include "types.h"
#include "vec.h"

struct SCR_HEADER;
struct MOTION_DATA;
struct ESP_CONTROL;
class cObj;


enum eEffDataType
{
    eEffDataType_0,
    eEffDataType_1,
    eEffDataType_6 = 6,
    eEffDataType_58 = 0x58,
    eEffDataType_D7 = 0xD7,
    eEffDataType_Om1f = 0x177,
    eEffDataType_Ome9 = 0x241,
    eEffDataType_Ol00 = 0x258,
    eEffDataType_Ol01 = 0x259,
    eEffDataType_Ol02 = 0x25A,
    eEffDataType_Ol25 = 0x27D,
    eEffDataType_Ol40 = 0x298
};

enum eEffId
{
    eEffId_0,
    eEffId_1,
    eEffId_2 = 2,
    eEffId_3 = 3,
    eEffId_4 = 4,
    eEffId_5 = 5,
    eEffId_6 = 6,
    eEffId_7 = 7,
    eEffId_8 = 8,
    eEffId_9 = 9,
    eEffId_10 = 10,
    eEffId_0B = 0x0B,
    eEffId_0C = 0x0C,
    eEffId_0D = 0x0D,
    eEffId_0E = 0x0E,
    eEffId_0F = 0x0F,
    eEffId_16 = 16,
    eEffId_17 = 17,
    eEffId_19 = 19,
    eEffId_20 = 20,
    eEffId_26 = 26,
    eEffId_28 = 28,
    eEffId_12 = 0x12,
    eEffId_6D = 0x6D,
    eEffId_CB = 0xCB,
    eEffId_201 = 201,
    eEffId_CC = 0xCC
};

enum eEspEraseMode
{
    eEspEraseMode_0,
    eEspEraseMode_2 = 2
};

/* GUESS: the name; four factors, 1.0f at first */
struct ESP_COLOR
{
    f32 r; /* 0x0 */
    f32 g; /* 0x4 */
    f32 b; /* 0x8 */
    f32 a; /* 0xC */

    ESP_COLOR() {}
    ESP_COLOR(f32 red, f32 green, f32 blue, f32 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }

    ESP_COLOR &operator*=(f32 s) {
        r *= s;
        g *= s;
        b *= s;
        a *= s;
        return *this;
    }
    ESP_COLOR &operator+=(const ESP_COLOR &o) {
        r += o.r;
        g += o.g;
        b += o.b;
        a += o.a;
        return *this;
    }
    ESP_COLOR operator+(const ESP_COLOR &o) const {
        return ESP_COLOR(*this) += o;
    }
    ESP_COLOR operator*(f32 s) const {
        return ESP_COLOR(*this) *= s;
    }
    /* GUESS: the name */
    void clamp(f32 min, f32 max) {
        if (r < min) {
            r = min;
        }
        if (g < min) {
            g = min;
        }
        if (b < min) {
            b = min;
        }
        if (a < min) {
            a = min;
        }
        if (r > max) {
            r = max;
        }
        if (g > max) {
            g = max;
        }
        if (b > max) {
            b = max;
        }
        if (a > max) {
            a = max;
        }
    }
};

/* What the caller of SetEffect wants to be different. */
struct tagEFF_PARAM
{
    tagEFF_PARAM()
        : m_Scale(1.0f, 1.0f, 1.0f), m_Color(1.0f, 1.0f, 1.0f, 1.0f), field_0x40(1.0f), field_0x44(0), m_Flag(0), m_PartsNo(-1), field_0x4d(0),
          m_TargetPartsNo(0), field_0x4f(0xFF), m_pTarget(0), m_EndFrame(0), field_0x72(0), m_Group(0), m_pControl(0) {
    }

    cVec m_Scale;       /* 0x00 */
    cVec m_Rot;         /* 0x10 */
    cVec m_Trans;       /* 0x20 */
    ESP_COLOR m_Color;  /* 0x30 */
    f32 field_0x40;     /* 0x40 */
    int field_0x44;     /* 0x44 */
    int m_Flag;         /* 0x48 eFlag */
    s8 m_PartsNo;       /* 0x4C -1: the one of the data, -4: no parent */
    u8 field_0x4d;      /* 0x4D */
    u8 m_TargetPartsNo; /* 0x4E part of m_pTarget */
    u8 field_0x4f;      /* 0x4F */
    cObj *m_pTarget;    /* 0x50 an object that the effect flies to or reaches to, may be 0 */
    cVec m_TargetPos;   /* 0x60 place on m_TargetPartsNo */
    u16 m_EndFrame;     /* 0x70 of the emitter, 0: no end */
    u16 field_0x72;     /* 0x72 */
    u8 m_Group;         /* 0x74 only data of this EST_DATA::m_Group */
    u8 field_0x75;      /* 0x75 */
    u16 field_0x76;     /* 0x76 */
    ESP_CONTROL *m_pControl; /* 0x78 may be 0 */
    /* size 0x80 */

    enum eFlag
    {
        FLAG_EVENT = 2,    /* made in an event, KillEventEsp removes it */
        FLAG_EVENT_OBJ = 8, /* the object is looked for by EST_DATA::m_EventObjId */
        FLAG_NO_SPEED_RATE = 0x40, /* moves as fast as usual, whatever espSys::m_SpeedRate says */
        FLAG_LINKED_PARTS = 0x80 /* a strip ends at cParts::m_pLinked */
    };
};

#define EST_MAGIC 0x545345 /* "EST" */

class espSys
{
public:
    espSys();
    virtual ~espSys();
    void roomInit();
    void roomExit();
    void effDataRegist(eEffDataType, void *);
    void effDataRelease(eEffDataType);
    void sstClearSetFlag();
    void checkArea(); /* GUESS: the name */
    int getEffT32Addr(eEffDataType, int);
    int *getEst(int type, int no); /* a file of effect data, 0: it is not there; begins with EST_MAGIC. GUESS: the name */

    int field_0x00;          /* 0x000 */
    void *field_0x04;        /* 0x004 ? */
    void *field_0x08;        /* 0x008 ? */
    int field_0x0c;          /* 0x00C */
    int field_0x10;          /* 0x010 */
    int field_0x14;          /* 0x014 ? */
    int field_0x18;          /* 0x018 ? */
    u8 field_0x1c[992];      /* 0x01C ?: 62 of 0x10 bytes, int first in each */
    u8 field_0x3fc[0x4];     /* 0x3FC */
    SCR_HEADER *field_0x400; /* 0x400 ? */
    SCR_HEADER *field_0x404; /* 0x404 ? */
    int field_0x408;         /* 0x408 */
    int field_0x40c;         /* 0x40C */
    int field_0x410;         /* 0x410 ? */
    int field_0x414;         /* 0x414 */
    int m_IsInArea;          /* 0x418 the player is in the area for EST_DATA::FLAG2_ONLY_IN_AREA */
    u8 field_0x41c;          /* 0x41C */
    u8 field_0x41d[0x3];     /* 0x41D */
    f32 m_SpeedRate;         /* 0x420 how fast the effects move, 1: as usual */
    /* 0x424: virtual table */
    /* size 0x428 */
};

extern espSys EspSys;

/* A piece of cEspVecPool::m_Vec. GUESS: the names of all */
struct ESP_VEC_BLOCK
{
    ESP_VEC_BLOCK *m_pPrev; /* 0x00 */
    ESP_VEC_BLOCK *m_pNext; /* 0x04 */
    u8 m_IsUsed;            /* 0x08 */
    u8 field_0x09;          /* 0x09 */
    s16 m_RefCnt;           /* 0x0A */
    cVec *m_pVec;           /* 0x0C */
    u16 m_Num;              /* 0x10 */
    u16 m_Frame;            /* 0x12 how long it has been there */

    void clear() {
        m_pPrev = 0;
        m_pNext = 0;
        m_IsUsed = 0;
        field_0x09 = 0;
        m_RefCnt = 0;
        m_Num = 0;
        m_pVec = 0;
        m_Frame = 0;
    }
};

/* Rows of vectors that are given out for a time. GUESS: the names of all */
class cEspVecPool
{
public:
    enum
    {
        BLOCK_NUM = 32,
        VEC_NUM = 1000,
        FRAME_MAX = 900 /* after so many frames a block is taken back */
    };

    void init();
    void update();
    int addRef(int no);  /* how many use it now; -1: there is no such block */
    int release(int no); /* the same */
    ESP_VEC_BLOCK *getBlock();
    void deleteBlock(ESP_VEC_BLOCK *pBlock);
    void addFree(ESP_VEC_BLOCK *pBlock); /* into the list of what is free, by its place */
    void joinFree();                     /* neighbours in it become one */

    ESP_VEC_BLOCK m_Block[BLOCK_NUM];   /* 0x0000 */
    ESP_VEC_BLOCK *m_pUsed[BLOCK_NUM];  /* 0x0300 */
    cVec m_Vec[VEC_NUM];                /* 0x0380 */
    ESP_VEC_BLOCK m_FreeHead;           /* 0x4200 */
    /* size 0x4220 */
};
extern cEspVecPool EspVecPool; /* GUESS: the name */

/* The files with the models of the effects and their motions. GUESS: the name of the class, no type information names it */
class cEspModel
{
public:
    enum
    {
        MODEL_NUM = 64,
        FILE_NUM = 1250
    };

    /* 0: it is not there */
    int getModel(int no, const SCR_HEADER **ppModel, u32 *pTexture); /* GUESS: what the last one is, for cModel::setupModel */
    int getMotion(int no, int motionNo, MOTION_DATA **ppMotion);

    void *m_pModel[MODEL_NUM]; /* 0x000 */
    void *m_pFile[FILE_NUM];   /* 0x100 by eEffDataType, each begins with "EMD" */
    /* size 0x1488 */
};

extern cEspModel EspModel;

void getEffTypeString(char *, eEffDataType);
void KillEffect(eEffDataType, eEffId, eEspEraseMode);
void KillEffect(const cObj *, int, eEspEraseMode);
void VanishEffect(eEffDataType, eEffId, eEspEraseMode, u8, bool);
int SetEffect(eEffDataType, eEffId, cObj *, tagEFF_PARAM *, int, cObj *);
int SetEffectPos(eEffDataType, eEffId, cObj *, const cVec &, f32, int);
void SetEffectParts(eEffDataType, eEffId, cObj *, int, f32, f32, f32, f32, int);

#endif

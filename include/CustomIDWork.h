/* Moves one part of the screen by the program, in place of the animation in its file. */
#ifndef CUSTOMIDWORK_H
#define CUSTOMIDWORK_H

#include "types.h"
#include "cIDParam.h"

/* a colour, 0x80 is the usual brightness */
union COL {
    u32 rgba;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    };
};

class CustomIDWork {
public:
    /* numbers of bits: m_MoveFlag */
    enum { MOVE_ON = 0, MOVE_X = 1, MOVE_Y = 2 };
    /* m_OffsetFlag; the SIN ones swing out and back without an end */
    enum { OFFSET_ON = 0, OFFSET_X = 1, OFFSET_X_SIN = 2, OFFSET_Y = 3, OFFSET_Y_SIN = 4 };
    /* m_ColorFlag, m_ScaleFlag */
    enum { ANIM_ON = 0, ANIM_NORMAL = 1, ANIM_SIN = 2 };
    enum { SIN_END = 180 }; /* degrees of one swing */

    CustomIDWork();
    ~CustomIDWork();
    void Initialize(cIDWork *pWork);
    void Main();
    void SetDisp(bool isDisp);
    void SetNoDisp(bool isNoDisp);
    void SetChildNoDisp(bool isNoDisp);
    void SetNumber(int number);
    void SetMessNo(int no);
    void SetW(int w); /* GUESS: the names of these four */
    void SetH(int h);
    void GetH(f32 *pH);
    void SetUV(f32 u0, f32 v0, f32 u1, f32 v1);
    void SetLocalPosX(int x);
    void SetLocalPosY(int y);
    void SetLocalPosXY(int x, int y);
    void SetOffsetPosX(int x);
    void SetOffsetPosY(int y);
    void SetOffsetPosXY(int x, int y);
    void SetMoveOffsetPosX(int from, int to, u16 frames);
    void SetMoveOffsetPosXSin(int to, u16 frames);
    void SetMoveOffsetPosY(int from, int to, u16 frames);
    void SetMoveOffsetPosYSin(int to, u16 frames); /* GUESS: the name */
    void ResetMoveOffsetPos();
    void SetColorAnimNormal(COL to, u16 frames);
    void SetColorAnimNormal(COL from, COL to, u16 frames);
    void SetColorAnimSin(COL from, COL to, u16 frames);
    void ResetColorAnim();
    void SetScaleAnimNormal(f32 from, f32 to, u16 frames);
    void SetScaleXAnimNormal(f32 from, f32 to, u16 frames); /* GUESS: the name; the height stays */
    void SetScaleAnimSin(f32 from, f32 to, u16 frames);
    void ResetScaleAnim();
    void SetLayer(u8 layer) {
        m_pWork->m_Layer = layer;
    }
    void ResetLayer() {
        m_pWork->m_Layer = m_Layer;
    }

    int field_0x00;         /* 0x00 */
    cIDWork *m_pWork;       /* 0x04 */
    u32 m_MoveFlag;         /* 0x08 MOVE_ON, MOVE_X, MOVE_Y; nothing starts it */
    f32 m_BaseX;            /* 0x0C */
    f32 m_BaseY;            /* 0x10 */
    f32 m_MoveFromX;        /* 0x14 */
    f32 m_MoveFromY;        /* 0x18 */
    f32 m_MoveToX;          /* 0x1C */
    f32 m_MoveToY;          /* 0x20 */
    u16 m_MoveFrames;       /* 0x24 */
    u16 m_MoveCount;        /* 0x26 */
    u32 m_OffsetFlag;       /* 0x28 OFFSET_ON... */
    f32 m_OffsetFromX;      /* 0x2C */
    f32 m_OffsetFromY;      /* 0x30 */
    f32 m_OffsetToX;        /* 0x34 */
    f32 m_OffsetToY;        /* 0x38 */
    f32 m_OffsetSwingX;     /* 0x3C how far it goes with OFFSET_X_SIN */
    f32 m_OffsetSwingY;     /* 0x40 */
    u16 m_OffsetFrames;     /* 0x44 with a swing: degrees for each frame */
    u16 m_OffsetCount;      /* 0x46 */
    u32 m_ColorFlag;        /* 0x48 ANIM_ON... */
    COL m_BaseColor;        /* 0x4C */
    COL m_ColorFrom;        /* 0x50 */
    COL m_ColorTo;          /* 0x54 */
    u16 m_ColorFrames;      /* 0x58 */
    u16 m_ColorCount;       /* 0x5A */
    u32 m_ScaleFlag;        /* 0x5C ANIM_ON... */
    f32 m_BaseScale;        /* 0x60 GUESS: the name; nothing sets it */
    f32 m_ScaleFromX;       /* 0x64 */
    f32 m_ScaleToX;         /* 0x68 */
    f32 m_ScaleFromY;       /* 0x6C */
    f32 m_ScaleToY;         /* 0x70 */
    u16 m_ScaleFrames;      /* 0x74 */
    u16 m_ScaleCount;       /* 0x76 */
    u8 m_Layer;             /* 0x78 */
    /* size 0x7C */
};

#endif

/* The motions of the models. */
#ifndef MOTION_H
#define MOTION_H

#include "types.h"

class cObjBase;

/* one number of a part that changes with the time. GUESS: the names of this type and of its members */
struct MOTION_TRACK {
    int m_PartsNo : 8;  /* 0x0 -1: a number of the motion itself */
    u32 m_No : 4;       /* which number of the part */
    u32 m_Type : 4;     /* how the number is kept, see MotionTrackFunc */
    u32 : 16;
    u8 field_0x4[0x8];  /* 0x4 */
    /* size 0xC */
};

/* the head of a motion file. GUESS: the names of this type and of its members */
struct MOTION_DATA {
    u16 getFrameNum() const { return m_FrameNum; } /* GUESS: the name */

    u8 field_0x00[0x4];      /* 0x00 */
    u16 m_FrameNum;          /* 0x04 */
    u8 m_TrackNum;           /* 0x06 */
    u8 field_0x07;           /* 0x07 */
    MOTION_TRACK m_Track[1]; /* 0x08 m_TrackNum of them */
};

/* the number of a track in a frame. GUESS: the name */
extern f32 (*MotionTrackFunc[])(void *pMotion, MOTION_TRACK *track, f32 frame);

int setMotionInfo(cObjBase *obj, u32 no, u32 blend, u32 flag, f32 speed, f32 frame, u16 mode);
int moveMotion(cObjBase *obj); /* return type ? */
void Add_nullspeed(cObjBase *pObj);
void SetMotionStep(cObjBase *obj, f32 step); /* how far moveMotion goes; 1 = as usual */
/* the number of the first sound in SE_BLK_EM that belongs to the motions of this one */
void SetSeqSEBase(cObjBase *obj, int no); /* GUESS: the name */
int GetSeqSEBase(cObjBase *obj);

/* A motion can hold numbers of its own beside those of the parts, as a colour (partsNo -1) */
int MotionIsHaveParam(void *pMotion, int partsNo, int no);
f32 MotionGetParam(void *pMotion, int partsNo, int no, f32 frame);

int GetSeqSEBase(cObjBase *obj); /* the number of the first sound of an enemy in its file */

#endif

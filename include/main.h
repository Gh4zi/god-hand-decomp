/* The start of the program, the picture on the screen and the files that are loaded first. */
#ifndef MAIN_H
#define MAIN_H

#include "types.h"
#include "objId.h"

/* GUESS: the names; the picture on the screen as a texture for the filters */
struct DISP_TEX {
    u8 m_On;          /* 0x00 */
    u8 m_No;          /* 0x01 0xFF: it is not in the list */
    u8 m_Unknown2;    /* 0x02 */
    u16 m_W;          /* 0x04 */
    u16 m_H;          /* 0x06 */
    int m_Unknown8;   /* 0x08 */
    u8 m_UnknownC[0xC]; /* 0x0C */
    u64 m_Tex0;       /* 0x18 */
    u64 m_Tex1;       /* 0x20 */
    u8 m_Unknown28[0x88]; /* 0x28 */

    void set(u32 addr, u32 psm);
};

/* a file of the player: its object, and its place in PlFile */
struct PL_FILE_TBL {
    eObjId m_Id;
    int m_No;
};

enum {
    PL_FILE_BODY = 0,
    PL_FILE_HAIR = 1,
    PL_FILE_NUM = 43
};

extern u32 *PlFile[PL_FILE_NUM];
extern const PL_FILE_TBL *PlFileTbl;
extern int FrameTime; /* GUESS: the name; how long the last frame took */

void SetEventFrame(int frame);
void loadPlayer(eObjId id);
void BootMovieTask();

#endif

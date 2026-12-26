/* The memory card. */
#ifndef CMC_H
#define CMC_H

#include "types.h"

/* Holds the module McPort, which does the work, for as long as a screen of the memory card is open. */
class cMc {
public:
    cMc();
    void LoadIrx(); /* the drivers. GUESS: the name */
    void DllLoad(bool isMove); /* isMove: the objects of the room move on meanwhile */
    void DllRelease();
    void Move();
    void Trans();

    u8 m_IsLoaded;   /* 0x00 */
    void *m_pRel;    /* 0x04 the module */
    int m_SavePoint; /* 0x08 eSavePoint, goes into the next saved game */
    int m_TopNo;     /* 0x0C the first row of the list as it was the last time, -1: not known */
    int m_CursorNo;  /* 0x10 the same for its cursor */
};

extern cMc Mc;

/* GUESS: the names of the next three. The screens, each in a task */
void SaveTaskStart(int no);
void LoadTaskStart(int no);
void BootTask(); /* the card is checked when the game starts */

#endif

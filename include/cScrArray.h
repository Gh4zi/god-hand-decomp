/* The objects of the scenery of the room. */
#ifndef CSCRARRAY_H
#define CSCRARRAY_H

#include "types.h"
#include "cObjBaseArray.h"

class cObj;

class cScrArray : public cObjPtrArrayWrapper {
public:
    cScrArray();
    void move();
    cObj *SearchScroll(unsigned long name); /* eight characters in one number; 0 = none */
    cObj *SearchScroll(const char *name) { return SearchScroll(nameToU64(name)); }

    /* GUESS: the name; the scenery gets dark or light again within so many frames */
    void setDarkWorld(int on, int time) {
        field_0x04 = on;
        field_0x08 = time;
        field_0x0c = time;
    }

    u8 field_0x04;   /* 0x04 */
    u8 field_0x05;   /* 0x05 one of two sets of pieces, see objScroll::field_0x32d */
    int field_0x08;  /* 0x08 */
    int field_0x0c;  /* 0x0C */
    f32 m_SpeedRate; /* 0x10 cEmManage::SetSpeedRate */
    /* size 0x14 or more */
};

extern cScrArray scrArray;

#endif

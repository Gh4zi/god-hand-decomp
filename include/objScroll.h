/* A piece of the scenery that moves by itself. */
#ifndef OBJSCROLL_H
#define OBJSCROLL_H

#include "cObj.h"

class objScroll : public cObj {
public:
    /* numbers of the bits of m_ScrollFlag, from the highest one */
    enum ScrollFlags {
        FLAG_1 = 1,  /* GUESS: it can be transparent; the rooms set it before they change the alpha of a layer */
        FLAG_ROT = 3 /* m_RotSpeed counts */
    };

    objScroll() : field_0x32c(0) {}
    virtual ~objScroll();
    virtual int Initialize();
    virtual void Move();
    virtual bool isClip() const;
    void Set_test(u64 test);

    /* GUESS: the names of these three */
    void onFlag(u32 no);
    void offFlag(u32 no);
    void setRotSpeed(const cVec &speed) {
        m_RotSpeed = speed;
        offFlag(FLAG_ROT);
        if (speed.x != 0.0f || speed.y != 0.0f || speed.z != 0.0f) {
            onFlag(FLAG_ROT);
        }
    }

    cVec field_0x310;     /* 0x310 */
    const MESH_INFO *m_pInfo; /* 0x320 */
    f32 m_ScrollU;        /* 0x324 how far the texture moves in each frame */
    f32 m_ScrollV;        /* 0x328 */
    u8 field_0x32c;       /* 0x32C */
    u8 field_0x32d[0x13]; /* 0x32D */
    cVec m_RotSpeed;      /* 0x340 for each frame. GUESS: the names of the members */
    u32 m_ScrollFlag[4];  /* 0x350 */
    /* size 0x360 */
};

void setScrollFlagScrollLayer(u32 layer, objScroll::ScrollFlags flag, bool on); /* all pieces of the layer */

#endif

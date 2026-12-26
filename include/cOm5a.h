/* A door with two sides; only what other files use so far. */
#ifndef COM5A_H
#define COM5A_H

#include "types.h"
#include "cOmBase.h"

class cOm5a : public cOmBase {
public:
    enum eOpenType {
        OPEN_TYPE_0
    };

    cOm5a();
    virtual ~cOm5a();
    virtual int Initialize();
    virtual void Move();
    void setClose();
    void setOpenFix();  /* open at once */
    void setCloseFix(); /* closed at once */
    u8 isOpen();
    u8 isActive(); /* it moves */
    void setOpenType(eOpenType type);
    void setFaceOpen();
    void setFaceClose();

    u8 field_0x600[0xD]; /* 0x600 */
    u8 m_IsOpen;         /* 0x60D */
    u8 m_IsActive;       /* 0x60E */
    u8 field_0x610[0x190]; /* 0x610 */
    /* size 0x7A0 */
};

#endif

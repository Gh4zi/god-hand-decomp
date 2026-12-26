/* The objects of the room. */
#ifndef COBJBASEARRAY_H
#define COBJBASEARRAY_H

#include "types.h"
#include "cObjPtrArrayWrapper.h"

class cObjBase;
class cOmBase;

/* eight characters in one number, as in cGameObj::m_SaveName; GUESS: the name */
inline u64 nameToU64(const char *name) {
    u64 id = 0;
    for (int i = 0; i < 8 && name[i]; i++) {
        id |= (u64)name[i] << (i * 8);
    }
    return id;
}

class cObjBaseArray : public cObjPtrArrayWrapper {
public:
    cObjBase **begin() { return (cObjBase **)cObjPtrArrayWrapper::begin(); }
    cObjBase **end() { return (cObjBase **)cObjPtrArrayWrapper::end(); }

    cOmBase *SearchOM(unsigned long name); /* by cGameObj::m_SaveName; 0 = none */
    cOmBase *SearchOM(const char *name) { return SearchOM(nameToU64(name)); }
};

extern cObjBaseArray objbaseArray;

#endif

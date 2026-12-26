/* The screens of the memory card, only what the main program uses so far. */
#ifndef CMCSAVE_H
#define CMCSAVE_H

#include "cMcSys.h"

class cMcSave : public cMcSys {
public:
    void Main();
};

class cMcLoad : public cMcSys {
public:
    void Main();
};

class cMcBoot : public cMcSys {
public:
    void Main();
};

extern cMcSave McSave;
extern cMcLoad McLoad;
extern cMcBoot McBoot;

#endif

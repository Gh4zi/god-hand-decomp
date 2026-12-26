/* The kinds of enemies whose data are loaded. */
#ifndef CEMDMANAGER_H
#define CEMDMANAGER_H

#include "cDataManager.h"

/* GUESS: the names of both */
int getLoadedNum(cDataManager *pManager);
int getLoadedId(cDataManager *pManager, u32 no); /* the eObjId of the one with that number, cDataHolder::ID_NONE: no more */

#endif

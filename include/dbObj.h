/* Makes and removes the objects of the game. */
#ifndef DBOBJ_H
#define DBOBJ_H

#include "types.h"
#include "objId.h"

class cObj;

/* 0: it could not be made */
cObj *CreateObj(eObjId id, eObjId id2);
cObj *CreateEventObj(eObjId id, eObjId id2);
/* GUESS: the names of all down to newEventObjData. CreateObj is makeObj and entryObj. */
cObj *newObjData(eObjId id, eObjId id2); /* its class, its number and its data file */
int isObjRoom(eObjId id);  /* the lists are not full */
int addObj(cObj *pObj);    /* 0: they are */
cObj *makeObj(eObjId id, eObjId id2); /* it is in no list yet */
cObj *entryObj(eObjId id, cObj *pObj); /* puts it into the lists; it is deleted if they are full */
cObj *makeEventObj(eObjId id, eObjId id2);
cObj *newEventObjData(eObjId id, eObjId id2);
void ReleaseObj(cObj *pObj);
void delObj(cObj *pObj);
void execReleaseObj(); /* the objects that ReleaseObj has marked are removed */
void releaseObjAll();  /* all objects and their memory */

#endif

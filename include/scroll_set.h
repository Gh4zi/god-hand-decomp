/* The scenery of a room, made from its file. */
#ifndef SCROLL_SET_H
#define SCROLL_SET_H

#include "types.h"

class objScroll;
struct MESH_DATA;
struct MESH_INFO;
struct SCR_HEADER;

/* GUESS: the names of all functions and types here */

/* the same piece twice, for one that has more than one mesh */
struct SCROLL_MESH {
    const MESH_DATA *m_pData; /* 0x0 */
    const void *m_pTex;       /* 0x4 */
};

extern s16 DebugEm50Hp; /* GUESS: the name; the energy of the enemy 0x250 in the room 0x45, when bit 144 or 145 of m_Flag58c is set */

void initScroll();
void addScrollMesh(const MESH_DATA *pData, const void *pTex); /* into the list of this room */
void setScrollMesh(objScroll *pScr, int no);                  /* gives a piece an entry of the list as one more mesh */
void createScroll(const MESH_INFO *pInfo, const MESH_DATA *pData, int no, u8 isTexArchive);
int createScrolls(const SCR_HEADER *pHeader, u8 isTexArchive);

#endif

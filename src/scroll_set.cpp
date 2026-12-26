#include "scroll_set.h"
#include "include_asm.h"
#include "Sys.h"
#include "cBoundingBox.h"
#include "cModel.h"
#include "cObjPtrArrayWrapper.h"
#include "dbObj.h"
#include "mesh.h"
#include "mtx.h"
#include "objScroll.h"
#include "stageData.h"

enum {
    SCROLL_MESH_NUM = 32
};

SCROLL_MESH ScrollMesh[SCROLL_MESH_NUM];
u32 D_007559A8[SCROLL_MESH_NUM];

void initScroll() {
    Sys.m_Unknown600[0] = 0;
    for (u32 i = SCROLL_MESH_NUM; i > 0; i--) {
        ScrollMesh[i - 1].m_pData = 0;
        ScrollMesh[i - 1].m_pTex = 0;
        D_007559A8[i - 1] = 0;
    }
    bool isTexArchive = true;
    u32 *data = SearchData(Sys.m_pRoomData, "SCP", 0);
    Sys.m_pExtraTex = SearchData(data, "T3L", 0);
    if (Sys.m_pExtraTex == 0) {
        isTexArchive = false;
        Sys.m_pExtraTex = SearchData(data, "TM3", 0);
    }
    int no = 0;
    for (;;) {
        const SCR_HEADER *header = (const SCR_HEADER *)SearchData(data, "SCR", no);
        if (header) {
            createScrolls(header, isTexArchive);
            no++;
        } else {
            break;
        }
    }
}

void addScrollMesh(const MESH_DATA *pData, const void *pTex) {
    ScrollMesh[Sys.m_Unknown600[0]].m_pData = pData;
    ScrollMesh[Sys.m_Unknown600[0]].m_pTex = pTex;
    Sys.m_Unknown600[0]++;
}

void setScrollMesh(objScroll *pScr, int no) {
    const MESH_DATA *data = ScrollMesh[no].m_pData;
    const void *tex = ScrollMesh[no].m_pTex;
    if (data == 0 || tex == 0) {
        return;
    }
    MESH *mesh = newMesh();
    cBoundingBox box;
    mesh->setup(data, tex, 0x1001000, 1, &box, (cHeap *)0);
    mesh->setup(data, tex, 0x1001000, 1, &box, (u8 *)pScr->field_0x288);
    pScr->addMesh(mesh, box);
}

INCLUDE_ASM(createScroll__FPC9MESH_INFOPC9MESH_DATAiUc);

int createScrolls(const SCR_HEADER *pHeader, u8 isTexArchive) {
    for (int i = 0; i < pHeader->m_MeshNum; i++) {
        const MESH_INFO *info = (const MESH_INFO *)(pHeader->m_MeshOffset[i] + (u32)pHeader);
        createScroll(info, (const MESH_DATA *)(info->m_Offset + (u32)info), i, isTexArchive);
    }
    return pHeader->m_MeshNum;
}

INCLUDE_ASM(func_0031D6E8);

INCLUDE_ASM(func_0031D778);

INCLUDE_ASM(func_0031D928);

INCLUDE_ASM(func_0031D9F0);

INCLUDE_ASM(func_0031DA28);

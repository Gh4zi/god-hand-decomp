#include <new>
#include <string.h>

#include "PathFinding.h"
#include "include_asm.h"

PathFinding::PathFinding() {
    field_0x00 = 0;
    m_pLine = 0;
    m_pPoint = 0;
}

void PathFinding::init() {
    m_LineNum = 0;
    m_PointNum = 0;
    m_LineNoNum = 0;
}

INCLUDE_ASM(search__11PathFindingPiUiiii);

void PathFinding::setData(void *pData) {
    if (pData) {
        if (memcmp(pData, "PFD2", 4) == 0) {
            setData((HEAD *)((u8 *)pData + 4), (u8 *)pData + 0x20);
        }
    }
}

void PathFinding::setData(HEAD *pHead, u8 *pData) {
    if (!field_0x00) {
        m_pPoint = (PATH_POINT *)(pData + pHead->ofsPoint);
        m_pLine = (PATH_LINE *)(pData + pHead->ofsLine);
        m_pLineNo = (u16 *)(pData + pHead->ofsLineNo);
    } else {
        memcpy(m_pPoint, pData + pHead->ofsPoint, pHead->pointNum * sizeof(PATH_POINT));
        memcpy(m_pLine, pData + pHead->ofsLine, pHead->lineNum * sizeof(PATH_LINE));
        memcpy(m_pLineNo, pData + pHead->ofsLineNo, pHead->lineNoNum * sizeof(u16));
    }
    m_PointNum = pHead->pointNum;
    m_LineNum = pHead->lineNum;
    m_LineNoNum = pHead->lineNoNum;
    for (int i = 0; i < m_PointNum; i++) {
        m_pPoint[i].m_pLineNo = (u16 *)((u32)m_pPoint[i].m_pLineNo + (u32)m_pLineNo);
    }
}

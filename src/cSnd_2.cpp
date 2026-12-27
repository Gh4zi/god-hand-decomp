#include "Sys.h"
#include "cBgm.h"
#include "cBgmData.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cSnd.h"
#include "include_asm.h"
#include "objId.h"

SDE_LONG_HED *cBgmData::GetHeadPtr() {
    if (!IsReady()) {
        return 0;
    }
    return m_pHead;
}

INCLUDE_ASM(GetTblPtr__8cBgmDatai);

BGM_LEVEL *cSnd::GetBgmLevel(int no) {
    if (!m_pBgmTbl) {
        return 0;
    }
    return &m_pBgmTbl->m_pLevel[no];
}

BGM_TRACK *cSnd::GetBgmTrack(int no) {
    if (!m_pBgmTbl) {
        return 0;
    }
    return &m_pBgmTbl->m_pTrack[no];
}

s16 *cSnd::GetBgmTrackVol(int no) {
    if (!m_pBgmTbl) {
        return 0;
    }
    return &m_pBgmTbl->m_pTrackVol[no];
}

INCLUDE_ASM(GetBgmRoomAttr__4cSndiPi);

void cSnd::SetBgmTblNo(u32 a, int b) {
    SetBgmRoomAttr(a, b, 0.0f);
}

INCLUDE_ASM(SetBgmRoomAttr__4cSndUiif);

void cSnd::SetBgmAttr(u32 attr, f32 time) {
    m_BgmAttr = attr;
    SetBgmOutTime(time);
}

void cSnd::AddBgmAttr(u32 attr) {
    m_BgmAttr |= attr;
}

void cSnd::ClearBgmAttr(u32 attr) {
    m_BgmAttr &= ~attr;
}

u32 cSnd::GetBgmAttr() {
    return m_BgmAttr;
}

void cSnd::SetBgmDefAttr(u32 a, f32 b) {
    m_BgmDefAttr = a;
    SetBgmAttr(a, b);
}

void cSnd::AddBgmDefAttr(u32 attr) {
    m_BgmDefAttr |= attr;
    AddBgmAttr(attr);
}

void cSnd::ClearBgmDefAttr(u32 attr) {
    m_BgmDefAttr &= ~attr;
    ClearBgmAttr(attr);
}

void cSnd::SetBgmOutTime(f32 time) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        bgm->m_OutTime = time;
        bgm->m_Flag |= cBgm::FLAG_OUT_TIME;
    }
}

INCLUDE_ASM(func_002D0850);

INCLUDE_ASM(BgmControl__4cSnd);

void cSnd::SetBgmState(eBgmState state) {
    m_BgmState = state;
}

INCLUDE_ASM(SetBgmTbl__FUs9eBgmReqNo9eBgmState);

INCLUDE_ASM(func_002D0B88);

int cSnd::IsEmThere(int id) {
    for (EM_NODE *node = g_EmManage.m_List.m_pTop; node; node = node->m_pNext) {
        cEmBase *em = node->m_pEm;
        if (!em) {
            continue;
        }
        if (!isIdInRange(em->m_Id, OBJ_ID_EM00, OBJ_ID_OM00) || isIdInRange(em->m_Id, OBJ_ID_EMA0, OBJ_ID_OM00)) {
            continue;
        }
        if (em->checkDeadFlag()) {
            continue;
        }
        if (em->m_Id == id) {
            return 1;
        }
    }
    return 0;
}

int cSnd::GetEmBgmNo() {
    int no = BGM_REQ_ROOM;

    if (IsEmThere(0x209)) {
        no = 0x1B;
    } else if (IsEmThere(0x223)) {
        no = 0x2E;
    } else if (IsEmThere(0x220) || IsEmThere(0x221) || IsEmThere(0x222)) {
        no = 1;
    }
    return no;
}

INCLUDE_ASM(func_002D0D70);

INCLUDE_ASM(func_002D0EA0);

INCLUDE_ASM(BattleBgmAllPause__4cSndf);

INCLUDE_ASM(BattleBgmAllPauseOff__4cSndf);

int cSnd::BgmEventCheck(eBgmReqNo no) {
    return Snd.SearchBgm(0, no) != 0;
}

void cSnd::BgmEventSet(eBgmReqNo no, int a, int b) {
    cBgm *bgm = GetFreeBgm();
    if (bgm) {
        bgm->Standby(0, no, cBgm::KIND_EVENT_2, 0xFFFFFFFF, a, b);
    }
}

INCLUDE_ASM(BgmEventStart__4cSnd9eBgmReqNoii);

void cSnd::BgmEventFade(eBgmReqNo no, f32 a, f32 b, f32 c) {
    cBgm *bgm = SearchBgm(0, no);
    if (bgm) {
        if (c >= 0.0f) {
            bgm->setOutVol(bgm->getVol(0) * c, -1);
        }
        bgm->Fade(b, a);
    }
}

INCLUDE_ASM(BgmEventStop__4cSndb);

void cSnd::BgmEvDataInit(u32 a) {
    GetBgmData(1)->Release();
    GetBgmData(1)->Load(1, (int)a);
}

void cSnd::BgmEvDataEnd() {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if (bgm->GetBlk() == 1) {
            bgm->FadeOut(10.0f);
        }
    }
    GetBgmData(1)->Release();
}

int cSnd::BgmEvDataCheck() {
    if (GetBgmData(1)->IsFree() == 1) {
        return 1;
    }
    return GetBgmData(1)->IsReady();
}

INCLUDE_ASM(BgmEvCutSet__4cSndi);

INCLUDE_ASM(BgmEvCutCheck__4cSndi);

int cSnd::BgmEvSet(eBgmPt pt, eBgmReqNo no) {
    cBgm *bgm = SearchBgm(pt, no);
    if (bgm) {
        bgm->Stop();
    }
    bgm = GetFreeBgm();
    if (!bgm) {
        return 0;
    }
    if (!bgm->Standby(pt, no, cBgm::KIND_ONE_SHOT, 0xFFFFFFFF, 0, 0)) {
        return 0;
    }
    return 1;
}

int cSnd::BgmEvStart(eBgmPt pt, eBgmReqNo no, int a) {
    cBgm *bgm = SearchBgm(pt, no);
    if (bgm) {
        if (bgm->m_Flag & cBgm::FLAG_STANDBY) {
            bgm->Signal();
        }
        return 1;
    }
    bgm = GetFreeBgm();
    if (!bgm) {
        return 0;
    }
    if (!bgm->Start(pt, no, cBgm::KIND_ONE_SHOT, 0xFFFFFFFF, 0, 0)) {
        return 0;
    }
    bgm->setWait(a);
    return 1;
}

int cSnd::BgmEvIsReady(eBgmPt pt, eBgmReqNo no) {
    cBgm *bgm = SearchBgm(pt, no);
    if (bgm && !bgm->IsReady()) {
        return 0;
    }
    return 1;
}

INCLUDE_ASM(func_002D1E18);

void cSnd::BgmEvPause(eBgmPt pt, eBgmReqNo no) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if ((no == BGM_REQ_NONE || (bgm->GetBlk() == pt && bgm->m_BgmNo == no)) && bgm->m_Kind == cBgm::KIND_ONE_SHOT) {
            bgm->pause();
        }
    }
}

void cSnd::BgmEvReStart(eBgmPt pt, eBgmReqNo no, int a) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if ((no == BGM_REQ_NONE || (bgm->GetBlk() == pt && bgm->m_BgmNo == no)) && bgm->m_Kind == cBgm::KIND_ONE_SHOT) {
            bgm->Signal();
            if (a >= 0) {
                bgm->setWait(a);
            }
        }
    }
}

void cSnd::BgmEvFadeSet(eBgmPt pt, eBgmReqNo no, f32 a, f32 b, f32 c) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if (no == BGM_REQ_NONE || (bgm->GetBlk() == pt && bgm->m_BgmNo == no)) {
            if (c >= 0.0f) {
                bgm->setOutVol(bgm->getVol(0) * c, -1);
            }
            bgm->Fade(a, b);
        }
    }
}

void cSnd::BgmEvAllSuspend(f32 a) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        bgm->m_Flag |= 0x800;
        bgm->FadeOut(a);
    }
}

void cSnd::BgmEvAllSignal(f32 a) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if (bgm->m_Flag & 0x800) {
            bgm->ClearFlag(0x800);
            if (!(bgm->m_Flag & cBgm::FLAG_HOLD) && bgm->m_Step != cBgm::STEP_FADE_OUT) {
                bgm->FadeIn(a);
            }
        }
    }
}

void cSnd::BgmFadeOutAll(f32 a, eBgmPt pt, eBgmReqNo except) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if (bgm->GetBlk() == pt && bgm->m_BgmNo != except) {
            if (bgm->isPause() == 1) {
                bgm->FadeOut(3.0f);
            } else {
                bgm->FadeOut(a);
            }
        }
    }
}

cBgm *cSnd::GetFreeBgm() {
    for (int i = 0; i < BGM_MAX; i++) {
        if (!GetBgm(i)->IsUse()) {
            GetBgm(i)->Init();
            return GetBgm(i);
        }
    }
    return 0;
}

cBgm *cSnd::SearchBgm(int blk, int no) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if (bgm->GetBlk() == blk && bgm->m_BgmNo == no) {
            return bgm;
        }
    }
    return 0;
}

INCLUDE_ASM(func_002D22F0);

INCLUDE_ASM(BgmHitBeSet__4cSndbUs);

INCLUDE_ASM(func_002D2CF0);

void cSnd::SetBgmLevel(int a, eBgmReqNo no, int b, f32 c) {
    m_LevelBlk = a;
    m_LevelNo = no;
    m_Level = b;
    m_LevelTime = c;
}

cBgmData *cSnd::GetBgmData(int no) {
    return &m_pBgmData[no];
}

cBgm *cSnd::GetBgm(int no) {
    return &m_pBgm[no];
}

INCLUDE_ASM(func_002D2DC8);

INCLUDE_ASM(func_002D2E38);

INCLUDE_ASM(func_002D2EE8);

INCLUDE_ASM(func_002D2F78);

INCLUDE_ASM(func_002D3020);

INCLUDE_ASM(func_002D3050);

INCLUDE_ASM(func_002D30E0);

INCLUDE_ASM(func_002D3110);

INCLUDE_ASM(func_002D3190);

INCLUDE_ASM(func_002D31B0);

INCLUDE_ASM(func_002D31E0);

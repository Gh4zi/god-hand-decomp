#include "cMessage.h"
#include "cSnd.h"
#include "include_asm.h"
#include "messScript.h"
#include "stageData.h"
#include "Sys.h"

void cMessage::systemInit() {
    getMessage()->m_pData[DATA_SYSTEM] = (MESS_DATA *)SearchData(Sys.m_pSysData, "MSD", 0);
    getMessage()->m_pData[DATA_SYSTEM2] = (MESS_DATA *)SearchData(Sys.m_pSysData, "MSD", 1);
    m_Speed = 900;
    field_0xbf0 = 0;
}

INCLUDE_ASM(roomInit__8cMessage);

const u16 *cMessage::getMessageAddr(u16 no) const {
    MESS_DATA *data = m_pData[no >> 12];
    return (const u16 *)((u8 *)data + data->m_Entry[no & 0xFFF].m_Text);
}

INCLUDE_ASM(getRubyAddr__C8cMessageUs);

INCLUDE_ASM(getMessNo__8cMessageUsUs);

int cMessage::create(u32 no, cObj *obj, u8 group, s16 priority) {
    closeGroup(group);
    MessScript *mess = newWork(priority);
    if (mess == 0) {
        return MESS_NONE;
    }
    mess->init(no, group, obj);
    return mess->m_Id;
}

int cMessage::deleteWorkId(u16 id) {
    MessScript *mess = (MessScript *)searchWorkId(id);
    if (mess == 0) {
        return 0;
    }
    deleteWork(mess);
    return 1;
}

int cMessage::deleteMessNo(u16 no) {
    MessScript *mess = searchMessNo(no);
    if (mess == 0) {
        return 0;
    }
    deleteWork(mess);
    return 1;
}

void cMessage::deleteAll() {
    for (MessScript *mess = m_pTop; mess;) {
        mess = deleteWork(mess);
    }
}

void cMessage::closeAll() {
    for (MessScript *mess = m_pTop; mess; mess = mess->m_pNext) {
        mess->startClose();
    }
}

int cMessage::searchWorkId(u16 id) const {
    for (MessScript *mess = m_pTop; mess; mess = mess->m_pNext) {
        if (mess->m_Id == id) {
            return (int)mess;
        }
    }
    return 0;
}

MessScript *cMessage::searchMessNo(u16 no) {
    for (MessScript *mess = m_pTop; mess; mess = mess->m_pNext) {
        if (mess->m_No == no) {
            return mess;
        }
    }
    return 0;
}

INCLUDE_ASM(closeMessNo__8cMessageUs);

bool cMessage::ckMessage(u16 no) {
    return searchMessNo(no) != 0;
}

int cMessage::getWorkNum(u8 group) {
    int num = 0;
    for (MessScript *mess = m_pTop; mess; mess = mess->m_pNext) {
        if (mess->m_Group == group) {
            num++;
        }
    }
    return num;
}

void cMessage::closeGroup(u8 group) {
    for (MessScript *mess = m_pTop; mess; mess = mess->m_pNext) {
        if (mess->m_Group == group) {
            mess->startClose();
        }
    }
}

MessScript *cMessage::newWork(s16 priority) {
    MessScript *mess = m_pFree;
    if (mess == 0) {
        return 0;
    }
    m_pFree = mess->unlink();
    mess->clear();
    MessScript *prev = 0;
    MessScript *next;
    for (next = m_pTop; next; next = next->m_pNext) {
        if (priority >= next->m_Priority) {
            break;
        }
        prev = next;
    }
    m_NextId++;
    if (m_NextId == MESS_NONE) {
        m_NextId = 0;
    }
    mess->link(prev, next, priority, m_NextId);
    if (prev == 0) {
        m_pTop = mess;
    }
    return mess;
}

MessScript *cMessage::deleteWork(MessScript *mess) {
    if (mess->m_pPrev == 0) {
        m_pTop = mess->m_pNext;
    }
    mess->end();
    MessScript *next = mess->unlink();
    mess->link(0, m_pFree, 0, 0);
    m_pFree = mess;
    return next;
}

u8 cMessage::isField0xbf0() {
    return field_0xbf0;
}

void cMessage::clearField0xbf0() {
    field_0xbf0 = 0;
}

INCLUDE_ASM(move__8cMessage);

void cMessage::draw() {
    for (MessScript *mess = m_pTop; mess; mess = mess->m_pNext) {
        mess->draw();
    }
}

int cMessCommon::isSpaceCode(u16 code) {
    if ((code >> 15) == 0) {
        return 0;
    }
    if (isPageEndCode(code)) {
        return 1;
    }
    return (code & 0xFF00) == 0xA000;
}

int cMessCommon::isPageEndCode(u16 code) {
    if ((code >> 15) == 0) {
        return 0;
    }
    switch (code & 0xFF00) {
    case 0x8000:
    case 0x8100:
    case 0x8200:
    case 0x8300:
    case 0x8900:
    case 0x9000:
    case 0xA100:
    case 0xA500:
    case 0xA600:
    case 0xA700:
    case 0xD200:
    case 0xD900:
    case 0xDA00:
    case 0xE200:
    case 0xE400:
    case 0xE500:
    case 0xE700:
        return 1;
    }
    return 0;
}

int cMessCommon::getCodeSize(u16 code) {
    if ((code >> 15) != 0) {
        return code & 15;
    }
    return 1;
}

INCLUDE_ASM(getCodeTime__11cMessCommonPCUs);

INCLUDE_ASM(func_002AF348);

INCLUDE_ASM(func_002AF380);

INCLUDE_ASM(setEnvInit__13cMessDrawFont);

INCLUDE_ASM(setMessage__13cMessDrawFontUs);

INCLUDE_ASM(setBodyData__13cMessDrawFontPCUsN21);

INCLUDE_ASM(setRubyData__13cMessDrawFontPCUsT1);

INCLUDE_ASM(setDrawCounter__13cMessDrawFontii);

INCLUDE_ASM(setDrawPos__13cMessDrawFontff20eMessDrawFontPosAttr);

INCLUDE_ASM(setSpace__13cMessDrawFontff);

INCLUDE_ASM(func_002AF678);

INCLUDE_ASM(func_002AF688);

INCLUDE_ASM(setScale__13cMessDrawFontff);

INCLUDE_ASM(setFont__13cMessDrawFontii);

INCLUDE_ASM(func_002AF6B8);

INCLUDE_ASM(func_002AF6E0);

INCLUDE_ASM(func_002AF708);

INCLUDE_ASM(setOt__13cMessDrawFontii);

INCLUDE_ASM(setZ__13cMessDrawFontf);

INCLUDE_ASM(draw__13cMessDrawFontPfT1);

INCLUDE_ASM(func_002AFC08);

INCLUDE_ASM(func_002AFC48);

INCLUDE_ASM(func_002AFED0);

INCLUDE_ASM(func_002B0028);

INCLUDE_ASM(func_002B00A0);

INCLUDE_ASM(func_002B0208);

INCLUDE_ASM(func_002B0420);

INCLUDE_ASM(func_002B0480);

INCLUDE_ASM(func_002B04C0);

INCLUDE_ASM(func_002B0610);

INCLUDE_ASM(func_002B0700);

INCLUDE_ASM(func_002B0830);

INCLUDE_ASM(func_002B0908);

INCLUDE_ASM(func_002B0A58);

INCLUDE_ASM(func_002B0BE0);

INCLUDE_ASM(func_002B0D68);

INCLUDE_ASM(func_002B0EB8);

INCLUDE_ASM(func_002B0F20);

INCLUDE_ASM(func_002B1090);

INCLUDE_ASM(func_002B1168);

INCLUDE_ASM(func_002B1270);

INCLUDE_ASM(func_002B1290);

INCLUDE_ASM(func_002B12A0);

INCLUDE_ASM(func_002B12D8);

INCLUDE_ASM(func_002B1300);

INCLUDE_ASM(draw__10MessScript);

INCLUDE_ASM(func_002B17A8);

INCLUDE_ASM(func_002B17F8);

INCLUDE_ASM(func_002B1830);

INCLUDE_ASM(func_002B1890);

INCLUDE_ASM(func_002B1BE8);

INCLUDE_ASM(func_002B1C30);

INCLUDE_ASM(func_002B1C80);

INCLUDE_ASM(func_002B1F80);

INCLUDE_ASM(func_002B2058);

INCLUDE_ASM(clear__10MessScript);

INCLUDE_ASM(init__10MessScriptUsUcP4cObj);

INCLUDE_ASM(setMessage__10MessScriptUs);

void MessScript::setObj(cObj *obj) {
    m_pObj = obj;
}

void MessScript::link(MessScript *prev, MessScript *next, s16 priority, u16 id) {
    if (prev) {
        prev->m_pNext = this;
    }
    if (next) {
        next->m_pPrev = this;
    }
    m_pPrev = prev;
    m_pNext = next;
    m_Priority = priority;
    m_Id = id;
}

MessScript *MessScript::unlink() {
    if (m_pPrev) {
        m_pPrev->m_pNext = m_pNext;
    }
    if (m_pNext) {
        m_pNext->m_pPrev = m_pPrev;
    }
    return m_pNext;
}

void MessScript::end() {
    if (m_Flag & FLAG_USED) {
        if (m_pVoiceData) {
            Snd.SeDataDelete(m_VoiceId);
        }
        m_pVoiceData = 0;
        m_VoiceId = -1;
        if (!getMessage()->isField0xbf0()) {
            setCamera(0, 0);
        } else {
            getMessage()->clearField0xbf0();
        }
        func_002B45E8();
        m_Flag &= ~FLAG_USED;
        m_State = STATE_END;
        m_Step = 0;
        m_StepSub = 0;
        m_StateSub = 0;
    }
}

void MessScript::startClose() {
    m_Flag |= FLAG_CLOSE;
    if (m_State != STATE_CLOSE && m_State != STATE_END) {
        m_State = STATE_CLOSE;
        m_Step = 0;
        m_StepSub = 0;
        m_StateSub = 0;
    }
}

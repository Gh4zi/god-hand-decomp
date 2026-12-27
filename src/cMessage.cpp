#include "cFont.h"
#include "cMessage.h"
#include "cSnd.h"
#include "include_asm.h"
#include "messScript.h"
#include "stageData.h"
#include "Sys.h"

enum { MESS_DIGITS = 4 }; /* the message with the letters 0 to 9 */

int isIcon(const u16 *code);
f32 getIconSize(); /* GUESS: the names of these two */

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

int cMessCommon::getDigitNum(int no) {
    int num = 1;

    for (int limit = 10; no >= limit; limit *= 10) {
        num++;
    }
    return num;
}

int cMessCommon::getLetterNum(u16 no) {
    int num = 0;
    const u16 *code = getMessage()->getMessageAddr(no);

    while (1) {
        if ((*code >> 15) != 0) {
            if ((*code & 0xFF00) == 0x8000) {
                break;
            }
        } else {
            num++;
        }
        code += getCodeSize(*code);
    }
    return num;
}

void cMessDrawFont::setEnvInit() {
    m_Flag = 0;
    setBodyData(0, 0, 0);
    setRubyData(0, 0);
    setDrawCounter(0, 0);
    setDrawPos(0.0f, 0.0f, (eMessDrawFontPosAttr)2);
    if (Sys.m_Language == cSys::LANGUAGE_JP) {
        setSpace(2.0f, -10.0f);
    } else {
        setSpace(2.0f, -10.0f);
    }
    setRubySpace(1.0f, 0.0f);
    if (Sys.m_Language == cSys::LANGUAGE_JP) {
        setBaseScale(1.0f, 1.0f);
        setScale(1.0f, 1.0f);
    } else {
        setBaseScale(0.9f, 1.0f);
        setScale(0.9f, 1.0f);
    }
    setFont(3, 0);
    setRuby(true);
    setSelect(-1);
    setOt(6, 0xFFFFFFFF);
    setZ(65535.0f);
}

void cMessDrawFont::setMessage(u16 no) {
    const u16 *text = getMessage()->getMessageAddr(no);
    const u16 *ruby = getMessage()->getRubyAddr(no);
    setBodyData(text, text, 0);
    setRubyData(ruby, ruby);
    setDrawCounter(0, 0xFFFFFFF);
}

void cMessDrawFont::setBodyData(const u16 *text, const u16 *start, const u16 *end) {
    m_pText = text;
    m_pStart = start;
    m_pEnd = end;
}

void cMessDrawFont::setRubyData(const u16 *ruby, const u16 *start) {
    m_pRuby = ruby;
    m_pRubyStart = start;
}

void cMessDrawFont::setDrawCounter(int from, int to) {
    m_From = from;
    m_To = to;
}

void cMessDrawFont::setDrawPos(f32 x, f32 y, eMessDrawFontPosAttr attr) {
    m_PosX = x;
    m_PosY = y;
    m_Attr = attr;
}

void cMessDrawFont::setSpace(f32 x, f32 y) {
    m_SpaceX = x;
    m_SpaceY = y;
}

void cMessDrawFont::setRubySpace(f32 x, f32 y) {
    m_RubySpaceX = x;
    m_RubySpaceY = y;
}

void cMessDrawFont::setBaseScale(f32 x, f32 y) {
    m_BaseScaleX = x;
    m_BaseScaleY = y;
}

void cMessDrawFont::setScale(f32 x, f32 y) {
    m_ScaleX = x;
    m_ScaleY = y;
}

void cMessDrawFont::setFont(int kind, int palette) {
    m_FontKind = kind;
    m_Palette = palette;
}

void cMessDrawFont::setRuby(int on) {
    if (on) {
        m_Flag |= FLAG_RUBY;
    } else {
        m_Flag &= ~FLAG_RUBY;
    }
}

void cMessDrawFont::setShadow(int on) {
    if (on) {
        m_Flag |= FLAG_SHADOW;
    } else {
        m_Flag &= ~FLAG_SHADOW;
    }
}

void cMessDrawFont::setSelect(int no) {
    m_Select = no;
}

void cMessDrawFont::setOt(int type, u32 no) {
    m_OtType = type;
    m_OtNo = no;
}

void cMessDrawFont::setZ(f32 z) {
    m_Z = z;
}

INCLUDE_ASM(draw__13cMessDrawFontPfT1);

INCLUDE_ASM(drawLetter__13cMessDrawFontP13MESS_FONT_ENV);

INCLUDE_ASM(drawLetter__13cMessDrawFontPCUsN21P13MESS_FONT_ENViff);

INCLUDE_ASM(drawMessage__13cMessDrawFontUsP13MESS_FONT_ENViff);

void cMessDrawFont::drawCode(MESS_FONT_ENV *env) {
    switch (*m_pCode & 0xFF00) {
    case 0xA800:
        drawSelect();
        break;
    case 0x9300:
        drawNumber(env);
        break;
    case 0x9400:
        drawScrollMess(env);
        break;
    }
}

INCLUDE_ASM(drawSelect__13cMessDrawFont);

INCLUDE_ASM(drawNumber__13cMessDrawFontP13MESS_FONT_ENV);

void cMessDrawFont::drawScrollMess(MESS_FONT_ENV *env) {
    int time = m_To - m_Time;
    drawMessage(getScrollMessNo(), env, time, m_X, m_Y);
}

INCLUDE_ASM(func_002B0480);

INCLUDE_ASM(func_002B04C0);

INCLUDE_ASM(func_002B0610);

INCLUDE_ASM(func_002B0700);

INCLUDE_ASM(func_002B0830);

f32 cMessDrawFont::getCodeWidth(const u16 *code, MESS_FONT_ENV *env) {
    f32 width;

    if ((*code >> 15) != 0) {
        switch (*code & 0xFF00) {
        case 0xA800:
            width = getScaleX(env) * 40.0f;
            break;
        case 0x9300:
            width = getNumberWidth(getNumber(code), env);
            break;
        case 0x9400:
            width = getMessageWidth(getScrollMessNo(), env);
            break;
        default:
            width = 0.0f;
            break;
        }
    } else {
        if (!isIcon(code)) {
            width = Font->getWidth(*code) * getScaleX(env);
        } else {
            width = getIconSize() * getScaleX(env);
        }
    }
    return width;
}

f32 cMessDrawFont::getCodeHeight(const u16 *code, MESS_FONT_ENV *env) {
    f32 height;

    if ((*code >> 15) != 0) {
        switch (*code & 0xFF00) {
        case 0xA800:
            height = getScaleY(env) * 26.0f;
            break;
        case 0x9300:
            height = getNumberHeight(getNumber(code), env);
            break;
        case 0x9400:
            height = getMessageHeight(getScrollMessNo(), env);
            break;
        default:
            height = 0.0f;
            break;
        }
    } else {
        if (isIcon(code)) {
            height = getIconSize() * getScaleY(env);
            if (m_Flag & FLAG_RUBY) {
                height += (m_RubySpaceY + 12.0f) * m_ScaleY;
            }
        } else {
            height = Font->getHeight(*code) * getScaleY(env);
            if (m_Flag & FLAG_RUBY) {
                height += (m_RubySpaceY + 12.0f) * m_ScaleY;
            }
        }
    }
    return height;
}

f32 cMessDrawFont::getCodeLetterHeight(const u16 *code, MESS_FONT_ENV *env) {
    f32 height;

    if ((*code >> 15) != 0) {
        switch (*code & 0xFF00) {
        case 0xA800:
            height = getScaleY(env) * 26.0f;
            break;
        case 0x9300:
            height = getNumberHeight(getNumber(code), env);
            break;
        case 0x9400:
            height = getMessageHeight(getScrollMessNo(), env);
            break;
        default:
            height = 0.0f;
            break;
        }
    } else {
        if (isIcon(code)) {
            height = getIconSize() * getScaleY(env);
            if (m_Flag & FLAG_RUBY) {
                height += (m_RubySpaceY + 12.0f) * m_ScaleY;
            }
        } else {
            height = Font->getLetterHeight(*code) * getScaleY(env);
            if (m_Flag & FLAG_RUBY) {
                height += (m_RubySpaceY + 12.0f) * m_ScaleY;
            }
        }
    }
    return height;
}

f32 cMessDrawFont::getNumberWidth(int no, MESS_FONT_ENV *env) {
    int digitNum = cMessCommon::getDigitNum(no);
    f32 width = 0.0f;
    int unit = 1;

    for (u32 i = 1; i < digitNum; i++) {
        unit *= 10;
    }
    while (unit) {
        int digit = no / unit;
        u16 code = getMessage()->getMessageAddr(MESS_DIGITS)[digit];
        width += Font->getWidth(code) * getScaleX(env) + m_SpaceX * m_ScaleX;
        no -= digit * unit;
        unit /= 10;
    }
    return width - m_SpaceX * m_ScaleX;
}

int cMessDrawFont::isDigit(const u16 *code) {
    const u16 *digit = getMessage()->getMessageAddr(MESS_DIGITS);

    for (u32 i = 0; i < 10; i++, digit++) {
        if (*code == *digit) {
            return 1;
        }
    }
    return 0;
}

f32 cMessDrawFont::getNumberHeight(int no, MESS_FONT_ENV *env) {
    int digitNum = cMessCommon::getDigitNum(no);
    f32 height = 0.0f;
    int unit = 1;

    for (u32 i = 1; i < digitNum; i++) {
        unit *= 10;
    }
    while (unit) {
        int digit = no / unit;
        u16 code = getMessage()->getMessageAddr(MESS_DIGITS)[digit];
        f32 letter = Font->getHeight(code) * getScaleY(env);
        if (height < letter) {
            height = letter;
        }
        no -= digit * unit;
        unit /= 10;
    }
    if (m_Flag & FLAG_RUBY) {
        height += (m_RubySpaceY + 12.0f) * m_ScaleY;
    }
    return height;
}

f32 cMessDrawFont::getMessageWidth(u16 no, MESS_FONT_ENV *env) {
    f32 width = 0.0f;
    const u16 *code = getMessage()->getMessageAddr(no);

    while (1) {
        if ((*code >> 15) != 0) {
            if ((*code & 0xFF00) == 0x8000) {
                break;
            }
        } else {
            width += Font->getWidth(*code) * getScaleX(env) + m_SpaceX * m_ScaleX;
        }
        code += cMessCommon::getCodeSize(*code);
    }
    return width - m_SpaceX * m_ScaleX;
}

f32 cMessDrawFont::getMessageHeight(u16 no, MESS_FONT_ENV *env) {
    f32 height = 0.0f;
    const u16 *code = getMessage()->getMessageAddr(no);

    while (1) {
        if ((*code >> 15) != 0) {
            if ((*code & 0xFF00) == 0x8000) {
                break;
            }
        } else {
            f32 letter = Font->getHeight(*code) * getScaleY(env);
            if (height < letter) {
                height = letter;
            }
        }
        code += cMessCommon::getCodeSize(*code);
    }
    if (m_Flag & FLAG_RUBY) {
        height += (m_RubySpaceY + 12.0f) * m_ScaleY;
    }
    return height;
}

int cMessDrawFont::getNumber(const u16 *code) {
    return getMessage()->m_Number[code[1]];
}

u16 cMessDrawFont::getScrollMessNo() {
    return getMessage()->m_ScrollMessNo;
}

/* the first letters are pictures of the buttons */
int isIcon(const u16 *code) {
    switch (*code) {
    case 0: return 1;
    case 1: return 1;
    case 2: return 1;
    case 3: return 1;
    case 4: return 1;
    case 5: return 1;
    case 6: return 1;
    case 7: return 1;
    case 8: return 1;
    case 9: return 1;
    case 10: return 1;
    case 11: return 1;
    case 12: return 1;
    case 13: return 1;
    }
    return 0;
}

f32 getIconSize() {
    if (Sys.m_Language == cSys::LANGUAGE_JP) {
        return 26.0f;
    }
    return 32.0f;
}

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

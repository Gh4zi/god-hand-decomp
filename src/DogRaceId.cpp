#include "include_asm.h"
#include "DogRaceId.h"
#include "cCamera.h"
#include "cIDManager.h"
#include "cSnd.h"
#include "gp.h"
#include "packet.h"

DogRaceBetId::DogRaceBetId() : field_0x00(0) {
}

void DogRaceBetId::initialize() {
    m_Id.initialize((eIdData)ID_DATA_DOG_RACE, (eIdNo)0);
    m_Id.restartAnim();
    for (int i = 0; i < WORK_NUM; i++) {
        m_Work[i].Initialize(m_Id.getIDWork(i));
    }
    m_Work[WORK_SELECT_HELP].SetMessNo(0x101A);
    m_Work[WORK_SELECT_HELP_LIGHT].SetMessNo(0x101A);
    m_Work[WORK_BET_HELP].SetMessNo(0x101B);
    m_Work[WORK_BET_HELP_LIGHT].SetMessNo(0x101B);
    m_Work[WORK_NEVER].SetDisp(false);
    setDisp(WORK_NUM, false);
    setGold(0);
}

void DogRaceBetId::release() {
    m_Id.release();
}

void DogRaceBetId::move() {
    for (int i = 0; i < WORK_NUM; i++) {
        m_Work[i].Main();
    }
    m_Id.move();
}

INCLUDE_ASM(trans__12DogRaceBetId);

void DogRaceBetId::setDisp(int no, bool isDisp) {
    if (isDisp) {
        if (no == WORK_NUM) {
            for (int i = 0; i < WORK_NUM; i++) {
                if (i != WORK_NEVER) {
                    m_Work[i].SetDisp(true);
                }
            }
        } else if (no != WORK_NEVER) {
            m_Work[no].SetDisp(true);
        }
    } else {
        if (no == WORK_NUM) {
            for (int i = 0; i < WORK_NUM; i++) {
                if (i != WORK_NEVER) {
                    m_Work[i].SetDisp(false);
                }
            }
        } else if (no != WORK_NEVER) {
            m_Work[no].SetDisp(false);
        }
    }
}

void DogRaceBetId::setSelect(u16 no) {
    if (no < DOG_NUM) {
        int lineY[DOG_NUM] = {158, 194, 232, 271, 308};
        m_Work[WORK_CURSOR_LINE].SetLocalPosY(lineY[no]);
        int cursorY[DOG_NUM] = {159, 194, 236, 273, 311};
        m_Work[WORK_CURSOR].SetLocalPosY(cursorY[no]);
    }
}

void DogRaceBetId::setName(u16 no, int mess) {
    if (no < DOG_NUM) {
        m_Work[WORK_NAME + no].SetMessNo(mess);
        m_Work[WORK_NAME_LIGHT + no].SetMessNo(mess);
    }
}

void DogRaceBetId::setOdds(u16 no, int odds) {
    if (no < DOG_NUM) {
        odds = odds < ODDS_MAX + 1 ? odds : ODDS_MAX;
        int works[DOG_NUM][2] = {{14, 15}, {17, 18}, {20, 21}, {23, 24}, {26, 27}};
        m_Work[works[no][0]].SetNumber(odds / 10);
        m_Work[works[no][1]].SetNumber(odds - odds / 10 * 10);
    }
}

void DogRaceBetId::setPage(u8 page) {
    setDisp(WORK_NUM, false);
    switch (page) {
    case PAGE_SELECT:
        for (int i = 0; i < WORK_SELECT_HELP; i++) {
            setDisp(i, true);
        }
        setDisp(WORK_CURSOR, true);
        setDisp(WORK_GOLD, true);
        setDisp(WORK_SELECT_HELP, true);
        setDisp(WORK_SELECT_HELP_LIGHT, true);
        setDisp(WORK_NAME_LIGHT, true);
        setDisp(WORK_NAME_LIGHT + 1, true);
        setDisp(WORK_NAME_LIGHT + 2, true);
        setDisp(WORK_NAME_LIGHT + 3, true);
        setDisp(WORK_NAME_LIGHT + 4, true);
        setCursorMove(true);
        setArrowMove(false);
        break;
    case PAGE_BET:
        for (int i = 0; i < WORK_SELECT_HELP; i++) {
            setDisp(i, true);
        }
        setDisp(WORK_CURSOR, true);
        setDisp(WORK_GOLD, true);
        setDisp(WORK_BET_HELP, true);
        setDisp(WORK_BET_HELP_LIGHT, true);
        setDisp(WORK_BET_BACK, true);
        setDisp(WORK_BET, true);
        setDisp(WORK_BET_UNIT, true);
        setDisp(WORK_BET_UP, true);
        setDisp(WORK_BET_DOWN, false);
        setDisp(WORK_NAME_LIGHT, true);
        setDisp(WORK_NAME_LIGHT + 1, true);
        setDisp(WORK_NAME_LIGHT + 2, true);
        setDisp(WORK_NAME_LIGHT + 3, true);
        setDisp(WORK_NAME_LIGHT + 4, true);
        setCursorMove(false);
        setArrowMove(true);
        break;
    case PAGE_NONE:
        break;
    }
}

void DogRaceBetId::setBet(int gold) {
    int bet = m_BetMax < gold ? m_BetMax : gold;
    m_Work[WORK_BET].SetNumber(bet);
    if (bet <= 0) {
        setDisp(WORK_BET_UP, true);
        setDisp(WORK_BET_DOWN, false);
    } else if (gold >= m_BetMax) {
        setDisp(WORK_BET_UP, false);
        setDisp(WORK_BET_DOWN, true);
    } else {
        setDisp(WORK_BET_UP, true);
        setDisp(WORK_BET_DOWN, true);
    }
}

void DogRaceBetId::setBetMax(int gold) {
    m_BetMax = gold;
}

void DogRaceBetId::setGold(int gold) {
    m_Work[WORK_GOLD].SetNumber(gold);
}

void DogRaceBetId::setCursorMove(bool isMove) {
    if (isMove) {
        m_Work[WORK_CURSOR].SetMoveOffsetPosXSin(3, 16);
    } else {
        m_Work[WORK_CURSOR].ResetMoveOffsetPos();
    }
}

void DogRaceBetId::setArrowMove(bool isMove) {
    if (isMove) {
        m_Work[WORK_BET_UP].SetMoveOffsetPosYSin(-3, 16);
        m_Work[WORK_BET_DOWN].SetMoveOffsetPosYSin(3, 16);
    } else {
        m_Work[WORK_BET_UP].ResetMoveOffsetPos();
        m_Work[WORK_BET_DOWN].ResetMoveOffsetPos();
    }
}

DogRaceStartId::DogRaceStartId() : m_Flag(0) {
}

void DogRaceStartId::initialize() {
    m_Id.initialize((eIdData)ID_DATA_DOG_RACE, (eIdNo)2);
    m_Id.restartAnim();
    for (int i = 0; i < WORK_NUM; i++) {
        m_Work[i].Initialize(m_Id.getIDWork(i));
    }
    resetCount();
    setGoal(GOAL_OFF);
    setDisp(WORK_NUM, false);
}

void DogRaceStartId::release() {
    m_Id.release();
}

void DogRaceStartId::move() {
    moveCount();
    for (int i = 0; i < WORK_NUM; i++) {
        m_Work[i].Main();
    }
    m_Id.move();
}

void DogRaceStartId::trans() {
    m_Id.trans();
}

void DogRaceStartId::setDisp(int no, bool isDisp) {
    if (isDisp) {
        if (no == WORK_NUM) {
            for (int i = 0; i < WORK_NUM; i++) {
                m_Work[i].SetDisp(true);
            }
        } else {
            m_Work[no].SetDisp(true);
        }
    } else {
        if (no == WORK_NUM) {
            for (int i = 0; i < WORK_NUM; i++) {
                m_Work[i].SetDisp(false);
            }
        } else {
            m_Work[no].SetDisp(false);
        }
    }
}

void DogRaceStartId::startCount() {
    m_Step = 0;
    m_Flag |= 1 << FLAG_COUNT;
}

void DogRaceStartId::resetCount() {
    m_Work[WORK_3].SetDisp(false);
    m_Work[WORK_2].SetDisp(false);
    m_Work[WORK_1].SetDisp(false);
    m_Work[WORK_GO].SetDisp(false);
    m_Step = 0;
    bitOff(m_Flag, FLAG_COUNT);
}

void DogRaceStartId::moveCount() {
    if (bitTest(m_Flag, FLAG_COUNT)) {
        switch (m_Step) {
        case 0: {
            COL from;
            COL to;
            from.b = 0x80;
            from.g = 0x80;
            from.r = 0x80;
            from.a = 0;
            to.b = 0x80;
            to.g = 0x80;
            to.r = 0x80;
            to.a = 0x80;
            m_Work[WORK_3].SetColorAnimNormal(from, to, 20);
            m_Work[WORK_3].SetScaleAnimNormal(6.0f, 1.5f, 10);
            m_Work[WORK_3].SetDisp(true);
            m_Timer = 30;
            m_Step++;
            break;
        }
        case 1:
            if (m_Timer == 0) {
                m_Work[WORK_3].SetDisp(false);
                COL from;
                COL to;
                from.b = 0x80;
                from.g = 0x80;
                from.r = 0x80;
                from.a = 0;
                to.b = 0x80;
                to.g = 0x80;
                to.r = 0x80;
                to.a = 0x80;
                m_Work[WORK_2].SetColorAnimNormal(from, to, 20);
                m_Work[WORK_2].SetScaleAnimNormal(6.0f, 1.5f, 10);
                m_Work[WORK_2].SetDisp(true);
                m_Timer = 30;
                m_Step++;
            } else {
                if (m_Timer == 15) {
                    Snd.SeCall(SE_BLK_2, 0xB0, pCamWork->m_Pos.v, 0, 0);
                }
                m_Timer--;
            }
            break;
        case 2:
            if (m_Timer == 0) {
                m_Work[WORK_2].SetDisp(false);
                COL from;
                COL to;
                from.b = 0x80;
                from.g = 0x80;
                from.r = 0x80;
                from.a = 0;
                to.b = 0x80;
                to.g = 0x80;
                to.r = 0x80;
                to.a = 0x80;
                m_Work[WORK_1].SetColorAnimNormal(from, to, 20);
                m_Work[WORK_1].SetScaleAnimNormal(6.0f, 1.5f, 10);
                m_Work[WORK_1].SetDisp(true);
                m_Timer = 30;
                m_Step++;
            } else {
                if (m_Timer == 15) {
                    Snd.SeCall(SE_BLK_2, 0xB0, pCamWork->m_Pos.v, 0, 0);
                }
                m_Timer--;
            }
            break;
        case 3:
            if (m_Timer == 0) {
                m_Work[WORK_1].SetDisp(false);
                m_Work[WORK_GO].SetDisp(true);
                m_Timer = 30;
                m_Step++;
            } else {
                if (m_Timer == 15) {
                    Snd.SeCall(SE_BLK_2, 0xB0, pCamWork->m_Pos.v, 0, 0);
                }
                m_Timer--;
            }
            break;
        case 4:
            if (m_Timer == 0) {
                COL from;
                COL to;
                from.b = 0x80;
                from.g = 0x80;
                from.r = 0x80;
                from.a = 0x80;
                to.b = 0x80;
                to.g = 0x80;
                to.r = 0x80;
                to.a = 0;
                m_Work[WORK_GO].SetColorAnimNormal(from, to, 10);
                m_Timer = 10;
                m_Step++;
            } else {
                if (m_Timer == 20) {
                    Snd.SeCall(SE_BLK_2, 0xB1, pCamWork->m_Pos.v, 0, 0);
                }
                m_Timer--;
            }
            break;
        case 5:
            if (m_Timer == 0) {
                resetCount();
            } else {
                m_Timer--;
            }
            break;
        }
    }
}

void DogRaceStartId::setGoal(u8 type) {
    switch (type) {
    case GOAL_OFF:
    default:
        m_Work[WORK_GOAL].ResetColorAnim();
        m_Work[WORK_GOAL].SetOffsetPosX(-400);
        setDisp(WORK_GOAL, false);
        break;
    case GOAL_ON:
        m_Work[WORK_GOAL].ResetColorAnim();
        m_Work[WORK_GOAL].SetOffsetPosX(0);
        setDisp(WORK_GOAL, true);
        break;
    case GOAL_IN: {
        COL from;
        COL to;
        from.a = 0x80;
        from.b = 0x80;
        from.g = 0x80;
        from.r = 0x80;
        to.r = 0xD0;
        to.g = 0xD0;
        to.b = 0xD0;
        to.a = 0x80;
        m_Work[WORK_GOAL].SetColorAnimSin(from, to, 6);
        m_Work[WORK_GOAL].SetMoveOffsetPosX(-400, 0, 12);
        setDisp(WORK_GOAL, true);
        break;
    }
    case GOAL_OUT:
        m_Work[WORK_GOAL].SetMoveOffsetPosX(0, 400, 8);
        setDisp(WORK_GOAL, true);
        break;
    }
}

void DogRaceStartId::setMark(const cVec &pos, bool isDisp) {
    if (pCamWork) {
        cVec screen;
        screen = pCamWork->getScreenPos(pos);
        m_Work[WORK_MARK].SetLocalPosXY((int)screen.x, (int)screen.y);
        setDisp(WORK_MARK, isDisp);
    }
}

DogRaceResultId::DogRaceResultId() : field_0x00(0) {
}

void DogRaceResultId::initialize() {
    m_Id.initialize((eIdData)ID_DATA_DOG_RACE, (eIdNo)1);
    m_Id.restartAnim();
    for (int i = 0; i < WORK_NUM; i++) {
        m_Work[i].Initialize(m_Id.getIDWork(i));
    }
    setWinGold(0);
    setGold(0);
    m_Work[WORK_NEVER].SetDisp(false);
    setDisp(WORK_NUM, false);
}

void DogRaceResultId::release() {
    m_Id.release();
}

void DogRaceResultId::move() {
    for (int i = 0; i < WORK_NUM; i++) {
        m_Work[i].Main();
    }
    m_Id.move();
}

INCLUDE_ASM(trans__15DogRaceResultId);

void DogRaceResultId::setDisp(int no, bool isDisp) {
    if (isDisp) {
        if (no == WORK_NUM) {
            for (int i = 0; i < WORK_NUM; i++) {
                if (i != WORK_NEVER) {
                    m_Work[i].SetDisp(true);
                }
            }
        } else if (no != WORK_NEVER) {
            m_Work[no].SetDisp(true);
        }
    } else {
        if (no == WORK_NUM) {
            for (int i = 0; i < WORK_NUM; i++) {
                if (i != WORK_NEVER) {
                    m_Work[i].SetDisp(false);
                }
            }
        } else if (no != WORK_NEVER) {
            m_Work[no].SetDisp(false);
        }
    }
}

void DogRaceResultId::setWinGold(int gold) {
    m_Work[WORK_WIN_GOLD].SetNumber(gold);
}

void DogRaceResultId::setGold(int gold) {
    m_Work[WORK_GOLD].SetNumber(gold);
}

void DogRaceResultId::setResult(bool isDisp, bool isWin) {
    setDisp(1, isDisp);
    setDisp(2, isDisp);
    setDisp(3, isDisp);
    setDisp(4, isDisp);
    setDisp(5, isDisp);
    setDisp(WORK_DOG, isDisp);
    setDisp(WORK_DOG + 1, isDisp);
    setDisp(WORK_DOG + 2, isDisp);
    setDisp(WORK_DOG + 3, isDisp);
    setDisp(WORK_DOG + 4, isDisp);
    setDisp(11, isDisp);
    setDisp(WORK_NAME, isDisp);
    setDisp(WORK_NAME + 1, isDisp);
    setDisp(WORK_NAME + 2, isDisp);
    setDisp(WORK_NAME + 3, isDisp);
    setDisp(WORK_NAME + 4, isDisp);
    setDisp(WORK_NAME_LIGHT, isDisp);
    setDisp(WORK_NAME_LIGHT + 1, isDisp);
    setDisp(WORK_NAME_LIGHT + 2, isDisp);
    setDisp(WORK_NAME_LIGHT + 3, isDisp);
    setDisp(WORK_NAME_LIGHT + 4, isDisp);
    setDisp(17, isDisp);
    setDisp(WORK_WIN_GOLD, isDisp);
    setDisp(19, isDisp);
    setDisp(WORK_GOLD, isDisp);
    setDisp(WORK_CURSOR, isDisp);
    if (isWin) {
        COL from;
        COL to;
        from.a = 0x80;
        from.b = 0x80;
        from.g = 0x80;
        from.r = 0x80;
        to.r = 0xD0;
        to.g = 0xD0;
        to.b = 0xD0;
        to.a = 0x80;
        m_Work[WORK_WIN].SetColorAnimSin(from, to, 6);
        setDisp(WORK_WIN, isDisp);
    } else {
        COL from;
        COL to;
        from.a = 0x80;
        from.b = 0x80;
        from.g = 0x80;
        from.r = 0x80;
        to.r = 0xD0;
        to.g = 0xD0;
        to.b = 0xD0;
        to.a = 0x80;
        m_Work[WORK_LOSE].SetColorAnimSin(from, to, 6);
        setDisp(WORK_LOSE, isDisp);
    }
}

void DogRaceResultId::setRank(u8 rank, u8 no, int mess) {
    if (rank < DOG_NUM && no < DOG_NUM) {
        m_Work[WORK_NAME + rank].SetMessNo(mess);
        m_Work[WORK_NAME_LIGHT + rank].SetMessNo(mess);
        int posY[DOG_NUM] = {0, 37, 75, 113, 150};
        m_Work[WORK_DOG + no].SetLocalPosY(posY[rank]);
    }
}

void DogRaceResultId::setCursor(u16 rank) {
    if (rank < DOG_NUM) {
        int posY[DOG_NUM] = {2, 40, 76, 115, 153};
        m_Work[WORK_CURSOR].SetLocalPosY(posY[rank]);
    }
}

void DogRaceResultId::setCursorMove(bool isMove) {
    if (isMove) {
        m_Work[WORK_CURSOR].SetMoveOffsetPosXSin(3, 16);
    } else {
        m_Work[WORK_CURSOR].ResetMoveOffsetPos();
    }
}

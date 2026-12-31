#include "include_asm.h"
#include "cWorldTime.h"
#include "Sys.h"
#include "bit.h"
#include "dbClass.h"

enum {
    ROOM_TITLE = 0x21, /* GUESS: the name */
    FRAMES_SECOND = 30,
    FRAMES_MINUTE = 60 * FRAMES_SECOND,
    FRAMES_HOUR = 60 * FRAMES_MINUTE
};

cWorldTime WorldTime;

void cWorldTime::gameInit() {
    m_GlobalTime = 0;
}

void cWorldTime::roomInit() {
}

void cWorldTime::roomInitBegin() {
}

void cWorldTime::roomInitEnd() {
}

void cWorldTime::move() {
    moveGlobalTime();
    moveStageTime();
}

void cWorldTime::moveGlobalTime() {
    if (bitCk(Sys.m_StopFlag, 13)) {
        return;
    }
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER)) {
        return;
    }
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_DOOR_JUMP)) {
        return;
    }
    if (Sys.m_RoomNo == ROOM_TITLE) {
        return;
    }
    if ((Sys.m_Flag58c[2] & 0x800) && bitCk(Sys.m_Flag5e4, 27)) {
        return;
    }
    if (Sys.m_FrameRate != 1 || (Sys.m_FrameNo & 1)) {
        m_GlobalTime++;
    }
}

void cWorldTime::moveStageTime() {
    if (bitCk(Sys.m_StopFlag, 13)) {
        return;
    }
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER)) {
        return;
    }
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_DOOR_JUMP)) {
        return;
    }
    if (Sys.m_RoomNo == ROOM_TITLE) {
        return;
    }
    if ((Sys.m_Flag58c[2] & 0x800) && bitCk(Sys.m_Flag5e4, 27)) {
        return;
    }
    if (Sys.m_FrameRate != 1 || (Sys.m_FrameNo & 1)) {
        m_StageTime++;
    }
}

void cWorldTime::setGlobalTime(u32 time) {
    m_GlobalTime = time;
}

void cWorldTime::setStageTime(u32 time) {
    m_StageTime = time;
}

void cWorldTime::getHMS(u32 time, u32 *hour, u32 *minute, u32 *second) {
    u32 h = time / FRAMES_HOUR;
    time -= h * FRAMES_HOUR;
    u32 m = time / FRAMES_MINUTE;
    time -= m * FRAMES_MINUTE;
    u32 s = time / FRAMES_SECOND;
    if (hour) {
        *hour = h;
    }
    if (minute) {
        *minute = m;
    }
    if (second) {
        *second = s;
    }
}

void cWorldTime::getGlobalHMS(u32 *hour, u32 *minute, u32 *second) {
    getHMS(m_GlobalTime, hour, minute, second);
}

void cWorldTime::getStageHMS(u32 *hour, u32 *minute, u32 *second) {
    getHMS(m_StageTime, hour, minute, second);
}

dbClass::dbClass() {
}

dbClass::~dbClass() {
}

dbClass Debug;

INCLUDE_DATA

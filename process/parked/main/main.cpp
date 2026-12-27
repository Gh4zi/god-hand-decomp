/* The addresses kept in registers ($s3 DispPacketReady, $s4, $s6, $s7 = 1, $fp) must be loaded behind gameInit(), once for each soft reset: the outer loop must not be seen as a loop.
   Excluded: `while (1)` for it (66%). This `goto` gives 77.6%; with a local `cSys *pSys = &Sys` behind gameInit() 76%, there $s0 = &Sys lives over the inner loop as in the game, but the flags use it too.
   Next: that pointer only for the frame rate members and m_Field, &Sys anew for isType578, m_Flag5e4, m_StopFlag, m_Rand; compare with the way cGame.cpp loops. */
#include "main.h"
#include "Sys.h"
#include "bg_mode.h"
#include "cCollisionScroll.h"
#include "cCollisionUnit.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cDir.h"
#include "cDvd.h"
#include "cE3.h"
#include "cEvent.h"
#include "cFont.h"
#include "cGame.h"
#include "cIDManager.h"
#include "cMc.h"
#include "cMessage.h"
#include "cMovie.h"
#include "cNowLoading.h"
#include "cOtManager.h"
#include "cPadVib.h"
#include "cParts.h"
#include "cRelSys.h"
#include "cRoomSave.h"
#include "cScenario.h"
#include "cSnd.h"
#include "cSubScr.h"
#include "cTaskManager.h"
#include "classCFILTER_TAG.h"
#include "classFADE.h"
#include "dbObj.h"
#include "display.h"
#include "eekernel.h"
#include "gp.h"
#include "include_asm.h"
#include "libdma.h"
#include "libgraph.h"
#include "memory.h"
#include "mesh.h"
#include "pad.h"
#include "rnd.h"
#include "stageData.h"
#include "stdio.h"
#include "string.h"
#include "texture.h"
#include "tim2.h"
#include "worldLight.h"

enum {
    SOFT_RESET_KEYS = 0x90F,  /* L1, L2, R1, R2, START and SELECT together */
    SOFT_RESET_TIME = 15,
    CLEAR_IMAGE_W = 16,
    CLEAR_IMAGE_H = 16,
    ROOM_TITLE = 0x20
};

static const PL_FILE_TBL PlFileData[] = {
    {OBJ_ID_OM61, 26},
    {OBJ_ID_OM62, 27},
    {OBJ_ID_OM63, 28},
    {OBJ_ID_OM64, 29},
    {OBJ_ID_OM65, 30},
    {OBJ_ID_OM66, 31},
    {OBJ_ID_OM68, 32},
    {OBJ_ID_OM76, 34},
    {OBJ_ID_OM77, 35},
    {OBJ_ID_OMB7, 33},
    {OBJ_ID_OM79, 36},
    {OBJ_ID_OM7B, 37},
    {OBJ_ID_OM7C, 38},
    {OBJ_ID_OM80, 39},
    {OBJ_ID_OM6D, 40},
    {OBJ_ID_OM75, 41},
    {OBJ_ID_OMBE, 2},
    {OBJ_ID_ITEM_3C1, 4},
    {OBJ_ID_OMC6, 23},
    {OBJ_ID_OMC7, 24},
    {OBJ_ID_ITEM_LIFE_3C8, 3},
    {OBJ_ID_ITEM_LIFE_3D0, 10},
    {OBJ_ID_ITEM_3D1, 11},
    {OBJ_ID_ITEM_GOLD_3D2, 25},
    {OBJ_ID_ITEM_GOLD_3D6, 12},
    {OBJ_ID_ITEM_GOLD_1000_3D7, 13},
    {OBJ_ID_ITEM_GOLD_2000, 14},
    {OBJ_ID_ITEM_KEY, 16},
    {OBJ_ID_ITEM_3DA, 17},
    {OBJ_ID_ITEM_3DB, 18},
    {OBJ_ID_ITEM_3DC, 19},
    {OBJ_ID_ITEM_GOLD_1000, 20},
    {OBJ_ID_ITEM_GOLD_500, 21},
    {OBJ_ID_ITEM_GOLD_200, 22},
    {OBJ_ID_ITEM_3DF, 9},
    {OBJ_ID_ITEM_3E0, 5},
    {OBJ_ID_ITEM_3E1, 6},
    {OBJ_ID_ITEM_3DE, 7},
    {OBJ_ID_ITEM_3E2, 8},
    {OBJ_ID_ITEM_KEY_CARD, 15},
    {OBJ_ID_EM3F, 42},
    {OBJ_ID_NONE, 43}
};

const PL_FILE_TBL *PlFileTbl = PlFileData;
u8 DISPLAY_PAGE = 0;
u8 DISPLAY_PSM = SCE_GS_PSMCT24;
u32 FLICKER_RATE = 0x40; /* how much of a line is its own colour, 0x80: all; the rest comes from its neighbours */
int FLICKER_OFS = 16;    /* the distance of the neighbours in sixteenths of a line */
int TimerReset = 0;      /* 1: the interrupt of the picture sets the counter of timer 0 to 0, once */
int FIELD_OFS = 8;       /* how much lower the second half picture lies, in sixteenths of a line */

static DISP_TEX DispTex[5];
extern int D_00752D3C; /* only set to 0 */
cTaskManager GlobalTask;
u32 *PlFile[PL_FILE_NUM];
int SyncTime; /* the time from the last one until the picture was ready, with the sign changed */
u128 DispPacket[0x100]; /* draws the finished picture into the one that is shown */
volatile u32 VSyncCount;         /* pictures of the television since the last frame */
volatile int DispPacketReady;    /* DispPacket waits to be sent */
volatile u32 TimerCount;         /* the same as VSyncCount from timer 0 */
static u8 ClearImage[0x400] __attribute__((aligned(64)));

int VSyncHandler(int cause);
int TimerHandler(int cause);
void systemInit();
void taskInit();
void gameInit();
void checkSoftReset();
void softReset();
void makeDispPacket(int isHalf);
void swapDisplay();
void setDispEnv();
void initDispTex();
void initTimer();
void clearVram();
void LoadCoreTask();
void LoadPlayerTask();
void drawScaledPicture();
void initMoji();
void gameTask();

extern "C" {
void func_0030AC38();
void func_00306D10();
void func_00150AA8(cVram *pVram);
u8 func_002F1A90();
void func_002F1758();
void func_0030E538();
void func_0030E540();
void func_0030E548();
void func_0030E550();
void func_0030E558();
}
void execFilter();
void func_0031C348();

int main() {
    func_0030E538();
    func_0030E540();
    func_0030E548();
    func_0030E550();
    func_0030E558();
    systemInit();
    *GS_CSR |= 8;
    *T1_MODE = 0x8B;
    taskInit();
restart:
    {
        gameInit();
        Sys.m_Field = sceGsSyncV(0);
        while (1) {
            memset(Sys.m_Flag58c, 0, sizeof(Sys.m_Flag58c));
            DispPacketReady = 0;
            SyncTime -= *T1_COUNT;
            while (sceGsSyncPath(1, 0) != 0) {
            }
            if (!Sys.isType578()) {
                DispPacketReady = 1;
                if (bitCk(Sys.m_Flag5e4, 29)) {
                    while (VSyncCount < Sys.m_EventFrame) {
                        Movie.ExecServer();
                    }
                } else {
                    Sys.m_EventFrame = Sys.m_FrameRate;
                    while (VSyncCount < Sys.m_FrameRate) {
                        Movie.ExecServer();
                    }
                }
                if (DispPacketReady) {
                    sceGsSyncV(0);
                }
            } else {
                DispPacketReady = 1;
                if (bitCk(Sys.m_Flag5e4, 29)) {
                    while (TimerCount < Sys.m_EventFrame) {
                        Movie.ExecServer();
                    }
                } else {
                    Sys.m_EventFrame = Sys.m_FrameRate;
                    while (TimerCount < Sys.m_FrameRate) {
                        Movie.ExecServer();
                    }
                }
                if (DispPacketReady && sceDmaSync(SCE_DMA_GIF, 1, 0) == 0 && VSyncCount >= 0) {
                    sceDmaSend(SCE_DMA_GIF, DispPacket);
                    DispPacketReady = 0;
                }
            }
            Sys.m_FrameStep = 1.0f;
            Sys.m_Unknown560 = 4;
            Sys.m_FramesPerSec = 30;
            Sys.m_Unknown564 = 0;
            if (Sys.m_FrameRate == 1) {
                Sys.m_FrameStep = 0.5f;
                Sys.m_FramesPerSec = 60;
                Sys.m_Unknown560 = 2;
                Sys.m_Unknown564 = 1;
            }
            Movie.Move();
            VSyncCount = 0;
            TimerCount = 0;
            swapDisplay();
            func_0030AC38();
            OtManager.send();
            Sys.m_FrameNo++;
            Gp_reset();
            func_00306D10();
            OtManager.reset();
            checkSoftReset();
            if (bitCk(&Sys.m_Flag584, 15) && !bitCk(&Sys.m_Flag584, 14)) {
                softReset();
                goto restart;
            }
            func_00150AA8(&cVram_work);
            PadVib.moveCk();
            g_ps2.update();
            if (Sys.isType578() && !bitCkTop(Sys.m_StopFlag, 16)) {
                drawScaledPicture();
            }
            Font->move();
            irand();
            Sys.m_Rand = fRand1_1();
            GlobalTask.move();
            Fade.move();
            Dvd.Move();
            Snd.MoveDriver();
            if (Sys.m_FrameRate >= 2) {
                Movie.ExecServer();
            }
            execFilter();
            if (func_002F1A90()) {
                func_002F1758();
            }
        }
    }
    return 0;
}

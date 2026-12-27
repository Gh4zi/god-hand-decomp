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

INCLUDE_ASM(main);

INCLUDE_ASM(checkSoftReset__Fv);

INCLUDE_ASM(VSyncHandler__Fi);

INCLUDE_ASM(systemInit__Fv);

INCLUDE_ASM(softReset__Fv);

void taskInit() {
    bitOn(&Sys.m_Flag584, 14);
    OtManager.init();
    Sce()->systemInit();
    GlobalTask.init(4, 0x3000, 32);
    GlobalTask.setStackSize(0, 0x8000);
    GlobalTask.setStackSize(1, 0x8000);
    GlobalTask.allocStack();
    initMoji();
}

void gameInit() {
    printf("GAME INITIALIZE START\n");
    memset(&Sys.m_pRoomData, 0, 0x68);
    Sys.m_RoomNo = ROOM_TITLE;
    Sys.m_SpeedRate = 1.0f;
    cFilter_tag.clear();
    OtManager.reset();
    func_00306D10();
    initDispTex();
    Fade.init();
    SubScr->init();
    CoreSave.systemInit();
    g_RoomSave.systemInit();
    func_0031C348();
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
        g_E3.init();
    }
    printf("GAME START\n");
    if (!bitCk(&Sys.m_Flag584, 19)) {
        GlobalTask.execute(LoadCoreTask, 3);
    } else {
        GlobalTask.execute(gameTask, 0);
        GlobalTask.execute(LoadPlayerTask, 3);
    }
    NowLoading->init();
}

INCLUDE_ASM(makeDispPacket__Fi);

void swapDisplay() {
    if (bitCk(&Sys.m_Flag584, 28)) {
        makeDispPacket(1);
    } else {
        makeDispPacket(0);
    }
    if (bitCk(&Sys.m_Flag584, 29)) {
        iFlushCache(WRITEBACK_DCACHE);
    } else {
        FlushCache(WRITEBACK_DCACHE);
    }
    sceGsSwapDBuffDc(&Sys.m_DBuff, Sys.m_FrameNo);
    setDispEnv();
}

INCLUDE_ASM(setDispEnv__Fv);

INCLUDE_ASM(initDispTex__Fv);

void SetEventFrame(int frame) {
    if (frame < 2) {
        Sys.m_EventFrame = 2;
    } else {
        Sys.m_EventFrame = frame;
    }
}

INCLUDE_ASM(TimerHandler__Fi);

void initTimer() {
    *T0_COUNT = 0;
    *T0_COMP = 9609;
    *T0_MODE |= 0x1C2;
    AddIntcHandler(INTC_TIM0, TimerHandler, 0);
    EnableIntc(INTC_TIM0);
}

/* the whole memory of the GS, in blocks of 16 * 16 points */
INCLUDE_ASM(clearVram__Fv);

/* what every room needs */
void LoadCoreTask() {
    eDvdId id;

    bitOn(&Sys.m_Flag584, 14);
    bitOn(&Sys.m_Flag584, 18);
    Snd.LoadCommon();
    id = Dvd.ReadAlloc(SysFileName[SYS_FILE_CORE], (void **)&getSys()->m_pTex, SystemHeap, DVD_ID_NONE, 0, 0, 0);
    Dvd.CheckSleep(id);
    switch (Sys.m_Language) {
    case cSys::LANGUAGE_JP:
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_CORE_JPN], (void **)&getSys()->m_pSysData, SystemHeap, DVD_ID_NONE, 0, 0, 0);
        break;
    case cSys::LANGUAGE_US:
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_CORE_USA], (void **)&getSys()->m_pSysData, SystemHeap, DVD_ID_NONE, 0, 0, 0);
        break;
    case cSys::LANGUAGE_EN:
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_CORE_ENG], (void **)&getSys()->m_pSysData, SystemHeap, DVD_ID_NONE, 0, 0, 0);
        break;
    case cSys::LANGUAGE_FR:
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_CORE_FRA], (void **)&getSys()->m_pSysData, SystemHeap, DVD_ID_NONE, 0, 0, 0);
        break;
    case cSys::LANGUAGE_GE:
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_CORE_GER], (void **)&getSys()->m_pSysData, SystemHeap, DVD_ID_NONE, 0, 0, 0);
        break;
    case cSys::LANGUAGE_IT:
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_CORE_ITA], (void **)&getSys()->m_pSysData, SystemHeap, DVD_ID_NONE, 0, 0, 0);
        break;
    case cSys::LANGUAGE_SP:
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_CORE_SPA], (void **)&getSys()->m_pSysData, SystemHeap, DVD_ID_NONE, 0, 0, 0);
        break;
    }
    Dvd.CheckSleep(id);
    Font->systemInit();
    Message->systemInit();
    IDSys->pManager = IDManager;
    IDManager->systemInit(SearchData(getSys()->m_pSysData, "IDD", 0));
    bitOn(&Sys.m_Flag584, 19);
        if (!bitCk(Sys.m_Flag58c, 127)) {
        GlobalTask.execute(BootTask, 2);
    } else {
        GlobalTask.execute(gameTask, 0);
        GlobalTask.execute(LoadPlayerTask, 2);
    }
    GlobalTask.m_pTask->exit();
}

/* the player and what he can hold */
void LoadPlayerTask() {
    char name[12];
    eDvdId id;

    bitOn(&Sys.m_Flag584, 14);
    if (!bitCk(&Sys.m_Flag584, 18)) {
        Snd.LoadCommon();
    }
    bitOff(&Sys.m_Flag584, 18);
    id = DVD_ID_NONE;
    if (!bitCk(&Sys.m_Flag584, 13)) {
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_TEX], (void **)&Sys.m_pRoomHead, SystemHeap, id, 0, 0, 0);
        Dvd.CheckSleep(id);
        Dvd.CheckSleep(id);
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_ROOM_JUMP], (void **)&Sys.m_pRoomJumpTbl, SystemHeap, id, 0, 0, 0);
    }
    bitOn(&Sys.m_Flag584, 13);
    if (!bitCk(&Sys.m_Flag584, 10)) {
        int i = 0;
        for (const PL_FILE_TBL *pTbl = PlFileTbl; pTbl->m_Id != OBJ_ID_NONE; pTbl = &PlFileTbl[i]) {
            i++;
            Dvd.CheckSleep(id);
            FileNameFromObjId(name, pTbl->m_Id);
            id = Dvd.ReadAlloc(name, (void **)&PlFile[pTbl->m_No], SystemHeap, id, 0, 0, 0);
        }
        Dvd.CheckSleep(id);
    }
    if (!bitCk(&Sys.m_Flag584, 16)) {
        PlFile[PL_FILE_BODY] = (u32 *)_MemoryAlloc(0x1E6800, 64, SystemHeap);
        PlFile[PL_FILE_HAIR] = (u32 *)_MemoryAlloc(0x19800, 64, SystemHeap);
        switch (CoreSave.getCostumeNo()) {
        case 0:
        default:
            loadPlayer(OBJ_ID_PL00);
            break;
        case 1:
            loadPlayer(OBJ_ID_PL02);
            break;
        case 2:
            loadPlayer(OBJ_ID_PL05);
            break;
        case 3:
            loadPlayer(OBJ_ID_PL0F);
            break;
        case 4:
            loadPlayer(OBJ_ID_PL07);
            break;
        case 5:
            loadPlayer(OBJ_ID_PL10);
            break;
        case 6:
            loadPlayer(OBJ_ID_PL0E);
            break;
        case 7:
            loadPlayer(OBJ_ID_PL11);
            break;
        }
    }
    bitOn(&Sys.m_Flag584, 10);
    bitOn(&Sys.m_Flag584, 16);
    bitOff(&Sys.m_Flag584, 14);
    GlobalTask.m_pTask->exit();
}

void loadPlayer(eObjId id) {
    char name[12];
    eObjId hairId = OBJ_ID_PL01;
    eDvdId dvdId;

    switch (id) {
    case OBJ_ID_PL00:
        break;
    case OBJ_ID_PL09:
        hairId = OBJ_ID_PL0A;
        break;
    case OBJ_ID_PL05:
    case OBJ_ID_PL0F:
        hairId = OBJ_ID_PL06;
        break;
    case OBJ_ID_PL07:
    case OBJ_ID_PL10:
        hairId = OBJ_ID_PL08;
        break;
    case OBJ_ID_PL0E:
    case OBJ_ID_PL11:
        hairId = OBJ_ID_PL12;
        break;
    }
    FileNameFromObjId(name, id);
    Dir.getFileSize(name);
    dvdId = Dvd.Read(name, PlFile[PL_FILE_BODY], DVD_ID_NONE, 0, 0, 0);
    Dvd.CheckSleep(dvdId);
    FileNameFromObjId(name, hairId);
    Dir.getFileSize(name);
    Dvd.Read(name, PlFile[PL_FILE_HAIR], dvdId, 0, 0, 0);
    Dvd.CheckSleep(dvdId);
}

void BootMovieTask() {
    int no = Movie.Start(0, true);

    while (Movie.GetStatus(no) != 0) {
        GlobalTask.sleep(1);
    }
    Movie.Stop(no);
    GlobalTask.execute(gameTask, 0);
    GlobalTask.execute(LoadPlayerTask, 3);
    GlobalTask.m_pTask->exit();
}

INCLUDE_ASM(drawScaledPicture__Fv);

extern "C" void func_0030E538() {
}

extern "C" void func_0030E540() {
}

extern "C" void func_0030E548() {
}

extern "C" void func_0030E550() {
}

extern "C" void func_0030E558() {
}

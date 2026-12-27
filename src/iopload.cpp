/* The start of the hardware: the other processor (IOP) with its modules, the controllers, the disc, the sound. */
#include <new>
#include "Sys.h"
#include "cDvd.h"
#include "cMc.h"
#include "cMovie.h"
#include "cSnd.h"
#include "ctype.h"
#include "libcdvd.h"
#include "libdma.h"
#include "libgraph.h"
#include "memory.h"
#include "pad.h"
#include "sif.h"
#include "sifrpc.h"
#include "stdio.h"
#include "string.h"
#include "include_asm.h"

extern "C" void exit(int code);
extern "C" void func_0030ABD8();

classPAD_WORK g_ps2;

void classPAD_WORK::systemInit() {
    rebootIop();
    loadModules();
}

void classPAD_WORK::rebootIop() {
    sceSifInitRpc(0);
    while (!sceCdInit(SCECdINIT)) {
    }
    while (!sceSifRebootIop("cdrom0:\\MODULES\\IOPRP310.IMG;1")) {
    }
    while (!sceSifSyncIop()) {
    }
    sceSifInitRpc(0);
    while (!sceCdInit(SCECdINIT)) {
    }
    sceFsReset();
    sceCdMmode(SCECdDVD);
    sceSifLoadFileReset();
    if (sceSifInitIopHeap()) {
        printf("Error:sceSifInitIopHeap Error\n");
        exit(-1);
    }
}

void classPAD_WORK::loadModules() {
    loadIrxFile();
    while (loadModule("cdrom0:\\MODULES\\SIO2MAN.IRX;1", 0, 0) < 0) {
    }
    while (loadModule("cdrom0:\\MODULES\\PADMAN.IRX;1", 0, 0) < 0) {
    }
    sceDmaReset(1);
    func_0030ABD8();
    sceGsResetPath();
    if (Sys.isType578()) {
        sceGsResetGraph(0, 1, 3, 0);
    } else {
        sceGsResetGraph(0, 1, 2, 0);
    }
    sceGsSyncV(0);
    Dvd.Init();
    Snd.Init();
    Movie.Init();
    Mc.LoadIrx();
    init();
    freeIrxFile();
}

void classPAD_WORK::update() {
    if (!Dvd.IsDiscError()) {
        move();
    }
}

INCLUDE_ASM(loadModule__13classPAD_WORKPCciT1);

void classPAD_WORK::loadIrxFile() {
    sceCdRMode mode;
    sceCdlFILE file;

    memset(&mode, 0, sizeof(mode));
    mode.spindlctrl = SCECdSpinNom;
    sceCdSearchFile(&file, "\\MODULES\\IRX.IMS;1");
    u32 sectors = (file.size + 2047) / 2048;
    m_pIrx = (IRX_FILE *)_MemoryAlloc(sectors * 2048, 64, *DefalutHeap());
    sceCdRead(file.lsn, sectors, m_pIrx, &mode);
    sceCdSync(0);
}

void classPAD_WORK::freeIrxFile() {
    if (m_pIrx) {
        cHeap::owner(m_pIrx)->free(m_pIrx);
    }
}

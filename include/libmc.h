/* The library of the memory card; each command gives its result later, through sceMcSync(). */
#ifndef LIBMC_H
#define LIBMC_H

#include "types.h"

typedef struct {
    u8 Resv2, Sec, Min, Hour, Day, Month;
    u16 Year;
} sceMcStDateTime;

typedef struct {
    sceMcStDateTime _Create; /* 0x00 */
    sceMcStDateTime _Modify; /* 0x08 */
    u32 FileSizeByte;        /* 0x10 */
    u16 AttrFile;            /* 0x14 */
    u16 Reserve1;            /* 0x16 */
    u32 Reserve2;            /* 0x18 */
    u32 PdaAplNo;            /* 0x1C */
    u8 EntryName[32];        /* 0x20 */
} sceMcTblGetDir __attribute__((aligned(64)));

/* the results of the commands */
enum {
    sceMcResSucceed = 0,
    sceMcResChangedCard = -1,
    sceMcResNoFormat = -2,
    sceMcResFullDevice = -3,
    sceMcResNoEntry = -4,
    sceMcResDeniedPermit = -5,
    sceMcResNotEmpty = -6,
    sceMcResUpLimitHandle = -7,
    sceMcResFailReplace = -8,
    sceMcIniErrKernel = -101,   /* of sceMcInit() */
    sceMcIniErrOldMcserv = -120
};

/* of the memory cards; sceMcGetInfo() */
enum {
    sceMcTypePS2 = 2
};

extern "C" {
int sceMcInit(void);
int sceMcEnd(void);
int sceMcSync(int mode, int *cmd, int *result);
int sceMcChdir(int port, int slot, const char *name, char *pwd);
int sceMcOpen(int port, int slot, const char *name, int mode);
int sceMcClose(int fd);
int sceMcDelete(int port, int slot, const char *name);
int sceMcGetDir(int port, int slot, const char *name, u32 mode, int maxent, sceMcTblGetDir *table);
int sceMcMkdir(int port, int slot, const char *name);
int sceMcRead(int fd, void *buf, int size);
int sceMcWriteFast(int fd, const void *buf, int size);
int sceMcSeek(int fd, int offset, int mode);
int sceMcRename(int port, int slot, const char *oldName, const char *newName);
int sceMcFormat(int port, int slot);
int sceMcUnformat(int port, int slot);
int sceMcGetEntSpace(int port, int slot, const char *path);
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
}

#endif

/* The library of the disc drive. */
#ifndef _LIBCDVD_H_
#define _LIBCDVD_H_

#define SCECdPS2DVD 0x14
#define SCECdComplete 0x02

#define SCECdINIT 0
#define SCECdDVD 2
#define SCECdSpinNom 1

struct sceCdRMode {
    unsigned char trycount;    /* 0x0 */
    unsigned char spindlctrl;  /* 0x1 */
    unsigned char datapattern; /* 0x2 */
    unsigned char pad;         /* 0x3 */
};

struct sceCdlFILE {
    unsigned int lsn;      /* 0x00 */
    unsigned int size;     /* 0x04 */
    char name[16];         /* 0x08 */
    unsigned char date[8]; /* 0x18 */
    unsigned int flag;     /* 0x20 */
};

extern "C" {
int sceCdInit(int mode);
int sceCdMmode(int media);
int sceCdSearchFile(sceCdlFILE *fp, const char *name);
int sceCdRead(unsigned int lsn, unsigned int sectors, void *buf, sceCdRMode *mode);
int sceCdSync(int mode);
int sceCdGetDiskType(void);
int sceCdDiskReady(int mode);
}

#endif

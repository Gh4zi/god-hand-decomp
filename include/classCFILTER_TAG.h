/* The filters that change the finished picture; only what other files use. */
#ifndef CLASSCFILTER_TAG_H
#define CLASSCFILTER_TAG_H

#include "types.h"

/* a run of colours and one of strengths over a palette: up to eight points each, the colours between them follow */
struct CLUT_COLOR_SET_WORK {
    enum { POINT_NUM = 8, POS_LAST = 0xFF };

    union COLOR {
        struct {
            u8 r, g, b, a;
        } c;
        u32 rgba;
    };

    u16 m_ColorNum;             /* 0x00 */
    u16 m_AlphaNum;             /* 0x02 */
    COLOR m_Color[POINT_NUM];   /* 0x04 */
    u16 m_ColorPos[POINT_NUM];  /* 0x24 0 to POS_LAST */
    COLOR m_Alpha[POINT_NUM];   /* 0x34 only a is used */
    u16 m_AlphaPos[POINT_NUM];  /* 0x54 */
};

/* the filters that are on */
struct FILTER_WORK {
    u64 field_0x000;                    /* 0x000 */
    f32 field_0x008;                    /* 0x008 */
    f32 field_0x00c;                    /* 0x00C */
    u8 field_0x010;                     /* 0x010 */
    u8 field_0x011;                     /* 0x011 */
    u8 field_0x012;                     /* 0x012 */
    CLUT_COLOR_SET_WORK field_0x014;    /* 0x014 */
    CLUT_COLOR_SET_WORK field_0x078[4]; /* 0x078 */
    CLUT_COLOR_SET_WORK field_0x208;    /* 0x208 a scene does not touch it */
    u8 field_0x26c;                     /* 0x26C */
    u8 field_0x26d;                     /* 0x26D */
    s16 field_0x26e;                    /* 0x26E */
    s16 field_0x270;                    /* 0x270 */
    u16 field_0x272;                    /* 0x272 */
    CLUT_COLOR_SET_WORK field_0x274;    /* 0x274 */
};

/* those of one part of a room; the members have the names of FILTER_WORK */
struct ROOM_FILTER_DATA {
    u64 field_0x000;                    /* 0x000 */
    CLUT_COLOR_SET_WORK field_0x078[4]; /* 0x008 */
    CLUT_COLOR_SET_WORK field_0x274;    /* 0x198 */
    CLUT_COLOR_SET_WORK field_0x014;    /* 0x1FC */
    f32 field_0x008;                    /* 0x260 */
    f32 field_0x00c;                    /* 0x264 */
    u8 field_0x26c;                     /* 0x268 */
    u8 field_0x26d;                     /* 0x269 */
    u8 field_0x010;                     /* 0x26A */
    u8 field_0x26b;                     /* 0x26B */
    s16 field_0x26e;                    /* 0x26C */
    s16 field_0x270;                    /* 0x26E */
    u16 field_0x272;                    /* 0x270 */
    u16 field_0x272b;                   /* 0x272 */
};

/* the file "FI2" of a room */
struct FILTER_FILE {
    enum { ROOM_FILTER_NUM = 32 };

    u8 field_0x0000[0x10];                          /* 0x0000 */
    ROOM_FILTER_DATA m_DefaultFilter;               /* 0x0010 */
    ROOM_FILTER_DATA m_RoomFilter[ROOM_FILTER_NUM]; /* 0x0288 */
};

/* the kinds of palettes that Fil_clut_set makes */
enum eFilClut {
    FIL_CLUT_0,
    FIL_CLUT_1,
    FIL_CLUT_2,
    FIL_CLUT_DEPTH, /* the strength by the distance from the camera */
    FIL_CLUT_4,
    FIL_CLUT_5,
    FIL_CLUT_6
};
void Fil_clut_set(u32 type);
u32 ApplyMatrixClip(f32 *dst, const f32 (*mtx)[4], const f32 *src); /* GUESS: the name. dst = mtx * src; six bits: beyond which edges it is */
u32 ApplyMatrixClipNext(f32 *dst, const f32 *src); /* GUESS: the name. the same with the matrix of the last call; the bits of the last four corners, six each */

/* GUESS: the names of the methods */
class classCFILTER_TAG {
public:
    enum { PACKET_SIZE = 0x10000, PACKET2_SIZE = 0x4000 };

    classCFILTER_TAG() {
        m_Work.field_0x000 = 0;
        m_Flag = 0;
    }
    void clear();
    void initialize();
    void roomInit();
    void func_00299860(); /* does nothing */

    /* the packet of a frame: registers of the GS behind a tag that beginGif starts and endGif completes */
    void addReg(int no, u64 data);
    void addSt(int no, f32 s, f32 t);
    void beginGif(u8 eop, u64 regs);
    void endGif();
    void flush();
    void addReg2(int no, u64 data);
    void loadClut(int addr, u32 *pClut); /* a palette into the memory of the GS */
    void loadClutAlpha(int addr, u32 *pClut, int color); /* the strength is one of the colours: 0 red, 1 green, 2 blue */

    void drawDepthAlpha(); /* the strength of the picture becomes its depth */
    void drawBlur(); /* over itself, moved to four sides, by field_0x014 */
    void drawCrossBlur(); /* the bright places run out to four sides */
    void drawColorClut(); /* red, green and blue by the palette of field_0x078[1] */
    void drawColorClut2(); /* the same with field_0x078[2] */
    void drawAlphaClut(); /* the palette of field_0x078[0] */
    void drawDepthBlur(); /* unsharp by the distance */
    void drawAfterImage();
    /* the small pictures: from one to the other, a bit larger each second time */
    void copySmall(int from, int to);
    void clearSmall(int to);
    void copySmall(int from, int to, int x, int y);
    void blendSmall(int from, int to, int x, int y, int alpha);
    void addSmall(int from, int to, int x, int y, int alpha);
    void Filter_main();
    void func_002A0C60();
    void func_002A10E8();
    void func_002A1640();
    void func_002A1BF8();
    void saveFilter(ROOM_FILTER_DATA *pData, const FILTER_WORK *pWork);
    ROOM_FILTER_DATA *setRoomFilter(int no);
    void drawDepthBlur2(); /* the same with field_0x26e and field_0x270 */

    u8 m_Packet[PACKET_SIZE];                       /* 0x00000 */
    u64 *m_pPacket;                                 /* 0x10000 its end */
    u64 *m_pGifTag;                                 /* 0x10004 */
    u64 m_GifRegs;                                  /* 0x10008 */
    u32 m_RegNum;                                   /* 0x10010 */
    u16 m_GifEop;                                   /* 0x10014 */
    int m_IsLarge;                                  /* 0x10018 copySmall: larger this time */
    u8 field_0x1001c[0x64];                         /* 0x1001C */
    u8 m_Packet2[PACKET2_SIZE];                     /* 0x10080 */
    u64 *m_pPacket2;                                /* 0x14080 */
    u8 field_0x14084[0xC];                          /* 0x14084 */
    u32 m_RegNum2;                                  /* 0x14090 */
    u64 m_Flag;                                     /* 0x14098 filters that are always there, whatever the room has */
    u8 field_0x140a0[4];                            /* 0x140A0 */
    int field_0x140a4;                              /* 0x140A4 */
    int field_0x140a8;                              /* 0x140A8 */
    int field_0x140ac;                              /* 0x140AC */
    int field_0x140b0;                              /* 0x140B0 */
    u8 field_0x140b4[0x14];                         /* 0x140B4 */
    FILTER_WORK m_Work;                             /* 0x140C8 */
    FILTER_FILE m_File;                             /* 0x143A0 */
    u8 field_0x19528[0x5B0];                        /* 0x19528 */
    u8 field_0x19ad8;                               /* 0x19AD8 */
    u16 field_0x19ada;                              /* 0x19ADA */
    /* size 0x19ADC or more */
};

extern classCFILTER_TAG cFilter_tag;

#endif

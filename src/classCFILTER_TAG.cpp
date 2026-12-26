#include "classCFILTER_TAG.h"
#include "bit.h"
#include "cEventConfig.h"
#include "cOtManager.h"
#include "display.h"
#include "include_asm.h"
#include "packet.h"
#include "stageData.h"
#include "Sys.h"

/* GUESS: the names */
extern u8 DISPLAY_PAGE; /* where the picture lies in the memory of the GS, and its kind */
extern u8 DISPLAY_PSM;
extern u8 ClutCsmTbl[256]; /* the order of the colours of a palette in the memory of the GS */
extern u32 FilClutCsm[256] __attribute__((aligned(16))); /* a palette in that order */


INCLUDE_ASM(setEventNo__12cEventConfigi);

void classCFILTER_TAG::clear() {
    m_Work.field_0x000 = 0;
    field_0x140a8 = 0;
    field_0x140ac = 0;
    field_0x140b0 = 0;
    field_0x140a4 = 0;
}

void classCFILTER_TAG::initialize() {
    m_pPacket = (u64 *)((u32)m_Packet | 0x20000000) + 2;
    m_pPacket2 = (u64 *)((u32)m_Packet2 | 0x20000000) + 2;
}

INCLUDE_ASM(roomInit__16classCFILTER_TAG);

void classCFILTER_TAG::func_00299860() {
}

void classCFILTER_TAG::addReg(int no, u64 data) {
    m_pPacket[0] = data;
    m_pPacket[1] = no;
    m_pPacket += 2;
    m_RegNum++;
}

void classCFILTER_TAG::addSt(int no, f32 s, f32 t) {
    f32 *p = (f32 *)m_pPacket;

    p[0] = s;
    p[1] = t;
    m_pPacket[1] = no;
    m_pPacket += 2;
    m_RegNum++;
}

void classCFILTER_TAG::beginGif(u8 eop, u64 regs) {
    m_pGifTag = m_pPacket;
    m_GifEop = eop;
    m_GifRegs = regs;
    m_pPacket += 2;
    m_RegNum = 0;
}

void classCFILTER_TAG::endGif() {
    m_pGifTag[0] = SCE_GIF_SET_TAG(m_RegNum, m_GifEop, 0, 0, SCE_GIF_PACKED, 1);
    m_pGifTag[1] = m_GifRegs;
}

void classCFILTER_TAG::flush() {
    PACKET_TAG *pTag = (PACKET_TAG *)m_Packet;
    u32 qwc = ((((u32)m_pPacket & 0xFFFFFFF) - (u32)this) >> 4) - 1;

    u32 *pVif = pTag->vif;

    pTag->dma = DMA_TAG_END | qwc;
    pVif[0] = VIF1_FLUSH;
    pVif[1] = VIF1_NOP;
    if (qwc) {
        pVif[1] = VIF1_DIRECT | qwc;
    }
    OtManager.add(OT_TYPE_4, 4, this);
}

void classCFILTER_TAG::addReg2(int no, u64 data) {
    m_pPacket2[0] = data;
    m_pPacket2[1] = no;
    m_pPacket2 += 2;
    m_RegNum2++;
}

void classCFILTER_TAG::loadClut(int addr, u32 *pClut) {
    int num = 256;
    for (int i = 0; num; i++, num--) {
        FilClutCsm[i] = pClut[ClutCsmTbl[i]];
    }
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_BITBLTBUF, SCE_GS_SET_BITBLTBUF(0, 0, 0, addr, 1, 0));
    addReg(SCE_GS_TRXPOS, 0);
    addReg(SCE_GS_TRXREG, SCE_GS_SET_TRXREG(16, 16));
    addReg(SCE_GS_TRXDIR, 0);
    endGif();
    m_pPacket[0] = SCE_GIF_SET_TAG(64, 0, 0, 0, SCE_GIF_IMAGE, 0);
    m_pPacket[1] = 0;
    m_pPacket += 2;
    num = 128;
    for (int j = 0; num; j++, num--) {
        *m_pPacket = ((u64 *)FilClutCsm)[j];
        m_pPacket++;
    }
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    endGif();
}

INCLUDE_ASM(loadClutAlpha__16classCFILTER_TAGiPUii);

INCLUDE_ASM(func_00299DE0__16classCFILTER_TAG);

INCLUDE_ASM(func_0029AC10__16classCFILTER_TAG);

INCLUDE_ASM(func_0029BAB8__16classCFILTER_TAG);

INCLUDE_ASM(func_0029CE70__16classCFILTER_TAG);

INCLUDE_ASM(func_0029DA70__16classCFILTER_TAG);

INCLUDE_ASM(func_0029E2C0__16classCFILTER_TAG);

INCLUDE_ASM(func_0029E8E0__16classCFILTER_TAG);

INCLUDE_ASM(drawAfterImage__16classCFILTER_TAG);

void classCFILTER_TAG::copySmall(int from, int to) {
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((FILTER_ADDR + FILTER_SIZE * to) / 32, DISPLAY_W / 128, 0, 0));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR + FILTER_SIZE * from, DISPLAY_W / 128, 0, 8, FILTER_TH, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W / 2 * 16 + m_IsLarge * 18), (u32)(DISPLAY_H / 2 * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + DISPLAY_H / 2) * 16, 0xFFFF));
    }
    m_IsLarge ^= 1;
}

INCLUDE_ASM(clearSmall__16classCFILTER_TAGi);

void classCFILTER_TAG::copySmall(int from, int to, int x, int y) {
    y >>= 1;
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((FILTER_ADDR + FILTER_SIZE * to) / 32, DISPLAY_W / 128, 0, 0));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR + FILTER_SIZE * from, DISPLAY_W / 128, 0, 8, FILTER_TH, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 128; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, FILTER_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16 + x, DISPLAY_TOP * 16 + y, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W / 2 * 16 + m_IsLarge * 18), (u32)(DISPLAY_H / 2 * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16 + x, (DISPLAY_TOP + DISPLAY_H / 2) * 16 + y, 0xFFFF));
    }
    m_IsLarge ^= 1;
}

void classCFILTER_TAG::blendSmall(int from, int to, int x, int y, int alpha) {
    y >>= 1;
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((FILTER_ADDR + FILTER_SIZE * to) / 32, DISPLAY_W / 128, 0, 0));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 1, 2, 1, alpha));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR + FILTER_SIZE * from, DISPLAY_W / 128, 0, 8, FILTER_TH, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16 + x, DISPLAY_TOP * 16 + y, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W / 2 * 16 + m_IsLarge * 18), (u32)(DISPLAY_H / 2 * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16 + x, (DISPLAY_TOP + DISPLAY_H / 2) * 16 + y, 0xFFFF));
    }
    m_IsLarge ^= 1;
}

void classCFILTER_TAG::addSmall(int from, int to, int x, int y, int alpha) {
    y >>= 1;
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((FILTER_ADDR + FILTER_SIZE * to) / 32, DISPLAY_W / 128, 0, 0));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 2, 2, 1, alpha));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR + FILTER_SIZE * from, DISPLAY_W / 128, 0, 8, FILTER_TH, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 128; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, FILTER_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16 + x, DISPLAY_TOP * 16 + y, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W / 2 * 16 + m_IsLarge * 18), (u32)(DISPLAY_H / 2 * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16 + x, (DISPLAY_TOP + DISPLAY_H / 2) * 16 + y, 0xFFFF));
    }
    m_IsLarge ^= 1;
}

INCLUDE_ASM(Filter_main__16classCFILTER_TAG);

INCLUDE_ASM(func_002A0C60__16classCFILTER_TAG);

INCLUDE_ASM(func_002A10E8__16classCFILTER_TAG);

INCLUDE_ASM(func_002A1640__16classCFILTER_TAG);

INCLUDE_ASM(func_002A1BF8__16classCFILTER_TAG);

void classCFILTER_TAG::saveFilter(ROOM_FILTER_DATA *pData, const FILTER_WORK *pWork) {
    pData->field_0x000 = pWork->field_0x000;
    pData->field_0x078[0] = pWork->field_0x078[0];
    pData->field_0x078[1] = pWork->field_0x078[1];
    pData->field_0x078[2] = pWork->field_0x078[2];
    pData->field_0x078[3] = pWork->field_0x078[3];
    pData->field_0x014 = pWork->field_0x014;
    pData->field_0x274 = pWork->field_0x274;
    pData->field_0x008 = 0.0f;
    pData->field_0x00c = 255.0f;
    pData->field_0x26c = pWork->field_0x26c;
    pData->field_0x26d = pWork->field_0x26d;
    pData->field_0x010 = pWork->field_0x010;
    pData->field_0x26b = 0;
    pData->field_0x26e = pWork->field_0x26e;
    pData->field_0x270 = pWork->field_0x270;
    pData->field_0x272 = pWork->field_0x272;
    pData->field_0x272b = 0;
}

ROOM_FILTER_DATA *classCFILTER_TAG::setRoomFilter(int no) {
    FILTER_WORK *pWork = &cFilter_tag.m_Work;
    ROOM_FILTER_DATA *pData = 0;

    switch (no) {
    case 0:
        pData = &cFilter_tag.m_File.m_RoomFilter[0];
        break;
    case 1:
        pData = &cFilter_tag.m_File.m_RoomFilter[1];
        break;
    case 2:
        pData = &cFilter_tag.m_File.m_RoomFilter[2];
        break;
    case 3:
        pData = &cFilter_tag.m_File.m_RoomFilter[3];
        break;
    case 4:
        pData = &cFilter_tag.m_File.m_RoomFilter[4];
        break;
    case 5:
        pData = &cFilter_tag.m_File.m_DefaultFilter;
        break;
    }
    pWork->field_0x000 = pData->field_0x000;
    pWork->field_0x078[0] = pData->field_0x078[0];
    pWork->field_0x078[1] = pData->field_0x078[1];
    pWork->field_0x078[2] = pData->field_0x078[2];
    pWork->field_0x078[3] = pData->field_0x078[3];
    pWork->field_0x274 = pData->field_0x274;
    pWork->field_0x014 = pData->field_0x014;
    pWork->field_0x26c = pData->field_0x26c;
    pWork->field_0x010 = pData->field_0x010;
    pWork->field_0x26d = pData->field_0x26d;
    pWork->field_0x008 = pData->field_0x008;
    pWork->field_0x00c = pData->field_0x00c;
    pWork->field_0x26e = pData->field_0x26e;
    pWork->field_0x270 = pData->field_0x270;
    pWork->field_0x272 = pData->field_0x272;
    return pData;
}

/* sorts the points of a palette by their place */
static void sortPoint(s16 *pPos, u32 *pColor, int left, int right) {
    int i = left;
    int j = right;
    s16 mid = pPos[(left + right) / 2];

    for (;;) {
        while (pPos[i] < mid) {
            i++;
        }
        while (mid < pPos[j]) {
            j--;
        }
        if (i >= j) {
            break;
        }
        s16 pos = pPos[i];
        pPos[i] = pPos[j];
        pPos[j] = pos;
        u32 color = pColor[i];
        pColor[i] = pColor[j];
        pColor[j] = color;
        i++;
        j--;
    }
    if (left < i - 1) {
        sortPoint(pPos, pColor, left, i - 1);
    }
    if (j + 1 < right) {
        sortPoint(pPos, pColor, j + 1, right);
    }
}

INCLUDE_ASM(func_002A2ED0);

INCLUDE_ASM(Fil_clut_set__FUi);

INCLUDE_ASM(func_002A38E8);

INCLUDE_ASM(func_002A3930);

INCLUDE_ASM(func_002A39A8__16classCFILTER_TAG);

INCLUDE_ASM(func_002A48A8);

INCLUDE_ASM(func_002A4950);

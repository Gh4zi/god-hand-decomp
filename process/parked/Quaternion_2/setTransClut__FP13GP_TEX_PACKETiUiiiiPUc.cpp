/* 52.63%, 133 of 132 instructions, with the same operations but one. The game: $t1 = line * h, $a2 = max; first arm $v0 = $t1 + line - 1, $v1 = $t1;
   second arm $v0 = $a2 + line - 1, $v1 = $a2; then one divu for both, $v1 is the size. Tried: size first or last in the arms, `? :` for both values.
   Next: the size in a variable of its own that the first arm sets last; an inline function that gives size and number of lines. */
/* how many bytes a line of a picture has; 0: not known */
#define TEX_LINE_SIZE(size, psm, w) \
    switch (psm) { \
    case SCE_GS_PSMCT32: \
    case SCE_GS_PSMCT24: \
    case SCE_GS_PSMZ32: \
    case SCE_GS_PSMZ24: \
        size = (w) * 4; \
        break; \
    case SCE_GS_PSMCT16: \
    case SCE_GS_PSMCT16S: \
    case SCE_GS_PSMZ16: \
    case SCE_GS_PSMZ16S: \
        size = (w) * 2; \
        break; \
    case SCE_GS_PSMT8: \
    case SCE_GS_PSMT8H: \
        size = w; \
        break; \
    case SCE_GS_PSMT4: \
    case SCE_GS_PSMT4HL: \
    case SCE_GS_PSMT4HH: \
        size = (w) / 2; \
        break; \
    default: \
        return; \
    }


void setTransClut(GP_TEX_PACKET *pPacket, int psm, u32 tbp, int tbw, int w, int h, u8 *pClut) {
    int line;
    TEX_LINE_SIZE(line, psm, w);
    u32 all = line * h;
    u32 max = (0x80000 - line) / (u32)line * line;
    u32 size;
    u32 num;
    if (all < max) {
        num = (all + line - 1) / line;
        size = all;
    } else {
        num = (max + line - 1) / line;
        size = max;
    }
    pPacket->clut.set(pClut, (size + 15) >> 4, tbp, tbw, psm, w, num);
}

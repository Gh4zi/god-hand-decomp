/* 81.10%, 127 of 126 instructions. Everything but the middle is right: size and the number of lines.
   The game tests n * h < max, and both arms carry the trap of a division by the length of a line: the number of lines is worked out in each arm
   (here nobody uses it, so only the trap is left). See setTransClut, which has the same lines and uses the number. */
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


void setTransImage(GP_TEX_PACKET *pPacket, int psm, u32 tbp, int tbw, int w, int h, u8 *pImage) {
    int line;
    TEX_LINE_SIZE(line, psm, w);
    u32 size = line * h;
    u32 max = (0x80000 - line) / (u32)line * line;
    u32 num;
    if (size < max) {
        num = (size + line - 1) / line;
    } else {
        size = max;
        num = (size + line - 1) / line;
    }
    pPacket->image.set(pImage, (size + 15) >> 4, tbp, tbw, psm, w, h);
}

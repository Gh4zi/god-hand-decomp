/* 84.21%, 133 of 132 instructions, the middle is right; see setTransImage, it is the same difference.
   size and num must be set in this order in each arm (num first). What is left is one allocation: in the game the constant VIF1_DIRECT | 2 gets $t4 (ours $t3), and 0x3F (SCE_GS_TEXFLUSH) is
   loaded before the tag, ours last; everything else follows from it. In setTransImage 93.65% when the statement flushTag.vif[1] of GP_TRANS_FLUSH stands anywhere before the tag of the picture (then $t2, and its store is too early).
   Excluded by search: every single move of one of the 25 statements, set() for each register and tag (1024 combinations), 700 shuffles of the groups. setTransImageFast matches with the macro as it is.
   Next idea: a constant for the flush that is worked out in another way (its length in quadwords as a variable), so that its life is longer by one or two instructions. */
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
    u32 qwc = (size + 15) >> 4;
    pPacket->setClut(pClut, qwc, tbp, tbw, psm, w, num);
}

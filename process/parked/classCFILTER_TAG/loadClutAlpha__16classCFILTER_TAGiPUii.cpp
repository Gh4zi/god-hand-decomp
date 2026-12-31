/* main:0x299ba0. 99.31%, 144 of 144 instructions, class regs: two rows have another register. (u32)addr in the BITBLTBUF gives the early dsll32 $s1, $a1, 0 of the game; a local u32,
   wherever it stands, gives the same result. Next: tools/lreg.py on the two rows, the order of num and i in the loops. */
void classCFILTER_TAG::loadClutAlpha(int addr, u32 *pClut, int color) {
    int num = 256;
    for (int i = 0; num; i++, num--) {
        FilClutCsm[i] = pClut[ClutCsmTbl[i]];
    }
    if (color == 0) {
        num = 256;
        for (int i = 0; num; i++, num--) {
            FilClutCsm[i] = (FilClutCsm[i] & 0xFFFFFF) | (FilClutCsm[i] & 0xFF) << 24;
        }
    }
    if (color == 1) {
        num = 256;
        for (int i = 0; num; i++, num--) {
            FilClutCsm[i] = (FilClutCsm[i] & 0xFFFFFF) | (FilClutCsm[i] & 0xFF00) << 16;
        }
    }
    if (color == 2) {
        num = 256;
        for (int i = 0; num; i++, num--) {
            FilClutCsm[i] = (FilClutCsm[i] & 0xFFFFFF) | (FilClutCsm[i] & 0xFF0000) << 8;
        }
    }
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_BITBLTBUF, SCE_GS_SET_BITBLTBUF(0, 0, 0, (u32)addr, 1, 0));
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

/* main:0x299ba0. 97.2%, 144 of 144 instructions. The game computes addr << 32 at once, in the delay slot of the first loop (dsll32 $s1, $a1, 0);
   here $s1 holds addr and the shift stands at the BITBLTBUF. Next: the type of addr, a local for the register's value. */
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

/* main:0x29fde0. 91.38%, 115 of 116 instructions. The constants in front of the loop: the game keeps 0xFFFF << 32, that | 0x8000 and -1 in $fp, $s7, $s6 and loads
   0x800 in the loop; with the depth in a local 0x800 is kept and 0xFFFF << 32 is made in the loop. Excluded: 0x8000 for 0x800 * 16, W / 2 written out, FILTER_H in a local, the local
   as u32 or u64, at the top of the function, or only for the second point (91.38% too, 116 instructions, another order).
   Next: the same loop in copySmall matches; compare what the loop pass moves (tools/loops.py). */
void classCFILTER_TAG::clearSmall(int to) {
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((FILTER_ADDR + FILTER_SIZE * to) / 32, DISPLAY_W / 128, 0, 0));
    int z = 0xFFFF;
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, z));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + FILTER_H) * 16, z));
    }
}

/* 84%: ours 19, the game 18 instructions. The loop reads the character with lb and tests it again at the end (bnel; lb in the delay slot).
   Excluded: while with break, for with the pointer moved in the shift, u64 in place of s64. Next: a char local, the count tested behind the shift. */
void cOmItem::setBlockObj(const char *name) {
    u64 packed = 0;
    for (int i = 0; i < 8; i++) {
        if (*name == 0) {
            break;
        }
        int c = *name++;
        packed |= (s64)c << (i * 8);
    }
    m_BlockObj = packed;
}


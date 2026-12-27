/* 82.61%, 42 instructions for 46. Open: the constant 8 is in three registers ($a2 for divu, $v0 for the test for 0, $a0 never read),
   and the number is copied behind its load (lw $v1; blez $v1; daddu $a0,$v1). An inline function for the remainder gives 84.78%. (u32)pFile + (num * 4 + 0x10) is the sum of the game. */
static inline u32 alignUp(u32 n, u32 align) {
    return n + (align - n % align) % align;
}

int searchTexNo(const u32 *pFile, u64 name) {
    const TEX_SET *pSet = (const TEX_SET *)pFile;
    const u64 *pName = (const u64 *)alignUp((u32)&pSet->ofs[pSet->num], 8);
    if (getTexFileKind(pFile) != TEX_FILE_SET) {
        return -1;
    }
    for (int i = 0; i < pSet->num; i++) {
        if (pName[i] == name) {
            return i;
        }
    }
    return -1;
}

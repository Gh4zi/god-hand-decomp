/* 53%. The game keeps size / 4 in a second register and copies both pointers before each byte is read (daddu $v0, $a1; daddu $v1, $a2; lbu).
   Excluded: separate byte pointers, references to the word pointers. Next: a small inline function for each of the two loops. */
int cMcSave::saveDataCheck(void *pData0, void *pData1, unsigned int size) {
    unsigned int wordNum = size / 4;
    unsigned int byteNum = size % 4;
    u32 *pWord0 = (u32 *)pData0;
    u32 *pWord1 = (u32 *)pData1;

    for (unsigned int i = 0; i < wordNum; i++) {
        if (*pWord0++ != *pWord1++) {
            return false;
        }
    }
    for (unsigned int i = 0; i < byteNum; i++) {
        if (*(*(u8 **)&pWord0)++ != *(*(u8 **)&pWord1)++) {
            return false;
        }
    }
    return true;
}

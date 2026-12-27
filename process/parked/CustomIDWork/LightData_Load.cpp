/* LightData_Load__FP21LIGHT_1ROOM_SAVE_DATA
   73.9%. The loop is entered by a jump to its test at the end ("b" to "slti"), here the test is copied in front of it; pFile keeps its own register beside p. i = 0 at the top of the function is right. Next: a while or do loop with the test elsewhere, p set again in the loop head */
int LightData_Load(LIGHT_1ROOM_SAVE_DATA *pData) {
    int i = 0;
    int isLoaded = 0;
    char *pFile = (char *)SearchData(Sys.m_pRoomData, "LI3", 0);
    char *p = pFile;
    if (p && strcmp(p, "") == 0) {
        return 0;
    }
    memcpy(pData->m_Mark, p, sizeof(pData->m_Mark));
    if (memcmp(pData->m_Mark, "LI33", sizeof(pData->m_Mark)) != 0) {
        return isLoaded;
    }
    p = pFile + sizeof(pData->m_Mark);
    for (; i < LIGHT_1ROOM_SAVE_DATA::LIGHT_NUM; i++) {
        memcpy(&pData->m_Light[i], p, LIGHT_1ROOM_SAVE_DATA::DATA_SIZE);
        p += LIGHT_1ROOM_SAVE_DATA::DATA_SIZE;
        pData->m_pFog[i] = (LIGHT_FOG_TBL *)p;
        p += sizeof(LIGHT_FOG_TBL);
        memcpy(&pData->m_Light[i].m_LightNum, p, sizeof(int));
        p += sizeof(int);
        if (pData->m_Light[i].m_pLight == 0 && pData->m_Light[i].m_LightNum > 0) {
            pData->m_Light[i].m_pLight = (LIGHT_DATA_TBL *)_MemoryAlloc(pData->m_Light[i].m_LightNum * sizeof(LIGHT_DATA_TBL), 16, RoomHeap);
            if (pData->m_Light[i].m_pLight == 0) {
                return isLoaded;
            }
        }
        for (int j = 0; j < pData->m_Light[i].m_LightNum; j++) {
            memcpy(&pData->m_Light[i].m_pLight[j], p, sizeof(LIGHT_DATA_TBL));
            p += sizeof(LIGHT_DATA_TBL);
        }
    }
    isLoaded = 1;
    return isLoaded;
}

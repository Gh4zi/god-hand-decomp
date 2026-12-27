/* Light_curent_set2__11cWorldLightUi
   87.4%. All that is left: 0xFF of the test and 0xFF of the store in the first loop are in two registers ($t7, $t6), here in one; Del_LightData has two as well and matches. Next: another type or an inline for one of the two */
ROOM_LIGHT_DATA *cWorldLight::Light_curent_set2(u32 no) {
    ROOM_LIGHT_DATA *pRoom = &World_light_work.m_RoomData.m_Light[no];
    cWorldLight *pWork = &World_light_work;
    if (pRoom->m_pLight == 0) {
        return 0;
    }
    int num = 0;
    LIGHT_DATA_TBL light;
    for (int i = 0; i < pWork->m_LightNum; i++) {
        if (pWork->m_LightTbl[i].m_Type != LIGHT_DATA_TBL::TYPE_NONE && pWork->m_LightTbl[i].m_DelCode != 0) {
            memcpy(&light, &pWork->m_LightTbl[i], sizeof(light));
            pWork->m_LightTbl[i].m_Type = LIGHT_DATA_TBL::TYPE_NONE;
            memcpy(&pWork->m_LightTbl[num], &light, sizeof(light));
            num++;
        }
    }
    if (bitCk(Sys.m_Flag5e4, 29)) {
        return 0;
    }
    pWork->m_LightNum = num;
    for (int i = 0; i < pRoom->m_LightNum; i++) {
        if (pRoom->m_pLight[i].m_Type == LIGHT_DATA_TBL::TYPE_NONE) {
            continue;
        }
        if (pRoom->m_pLight[i].field_0x4c[1]) {
            memcpy(&pWork->m_LightTbl[pWork->m_LightNum], &pRoom->m_pLight[i], sizeof(LIGHT_DATA_TBL));
        } else {
            memcpy(&pWork->m_LightTbl[pWork->m_LightNum], &pRoom->m_pLight[i], sizeof(LIGHT_DATA_TBL));
        }
        pWork->m_LightNum++;
    }
    return pRoom;
}

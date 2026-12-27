/* Light_curent_set__11cWorldLightUi
   57%. The same cause as Light_curent_set2: 0xFF of the test and 0xFF of the store in the first loop are in two registers, here in one */
ROOM_LIGHT_DATA *cWorldLight::Light_curent_set(u32 no) {
    ROOM_LIGHT_DATA *pRoom = &World_light_work.m_RoomData.m_Light[no];
    cWorldLight *pWork = &World_light_work;
    if (pRoom == 0) {
        return 0;
    }
    m_CurrentNo = no;
    pWork->m_ScrColor = pRoom->m_ScrColor;
    pWork->m_ObjColor = pRoom->m_ObjColor;
    copyColor(&pWork->m_BgR, &pRoom->m_BgR);
    copyColor(&pWork->m_R1, &pRoom->m_R1);
    copyColor(&pWork->m_R2, &pRoom->m_R2);
    copyColor(&pWork->m_R3, &pRoom->m_R3);
    pWork->m_Near1 = pRoom->m_Near1;
    pWork->m_Far1 = pRoom->m_Far1;
    pWork->m_Near2 = pRoom->m_Near2;
    pWork->m_Far2 = pRoom->m_Far2;
    pWork->m_Near3 = pRoom->m_Near3;
    pWork->m_Far3 = pRoom->m_Far3;
    copyColor(&pWork->m_R4, &pRoom->m_R4);
    pWork->m_Near4 = pRoom->m_Near4;
    pWork->m_Far4 = pRoom->m_Far4;
    copyColor(&pWork->m_R5, &pRoom->m_R5);
    pWork->m_Near5 = pRoom->m_Near5;
    pWork->m_Far5 = pRoom->m_Far5;
    if (pRoom->m_pLight == 0) {
        return pRoom;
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
    pWork->m_LightNum = num;
    for (int i = 0; i < pRoom->m_LightNum; i++) {
        if (pRoom->m_pLight[i].m_Type == LIGHT_DATA_TBL::TYPE_NONE) {
            continue;
        }
        if (pRoom->m_pLight[i].field_0x4c[1]) {
            memcpy(&pWork->m_LightTbl[pWork->m_LightNum], &pRoom->m_pLight[i], sizeof(LIGHT_DATA_TBL));
            if (pWork->m_LightTbl[pWork->m_LightNum].m_Flag & LIGHT_DATA_TBL::FLAG_OFFSET) {
                pWork->m_LightTbl[pWork->m_LightNum].m_Pos.w = 1.0f;
                if (Getplayer()->getPartsNum() < (u32)pWork->m_LightTbl[pWork->m_LightNum].field_0x4c[0]) {
                    pWork->m_LightTbl[pWork->m_LightNum].m_pObj = Getplayer()->getParts(0);
                } else {
                    pWork->m_LightTbl[pWork->m_LightNum].m_pObj = Getplayer()->getParts(pWork->m_LightTbl[pWork->m_LightNum].field_0x4c[0]);
                }
            }
        } else {
            memcpy(&pWork->m_LightTbl[pWork->m_LightNum], &pRoom->m_pLight[i], sizeof(LIGHT_DATA_TBL));
        }
        pWork->m_LightNum++;
    }
    return pRoom;
}

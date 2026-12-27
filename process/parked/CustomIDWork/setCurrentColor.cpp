/* setCurrentColor__11cWorldLightUi
   86.4%. The same cause as Light_curent_set2 */
ROOM_LIGHT_DATA *cWorldLight::setCurrentColor(u32 no) {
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
    if (bitCk(Sys.m_Flag5e4, 29)) {
        return 0;
    }
    return pRoom;
}

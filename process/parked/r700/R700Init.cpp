/* r700 0x1a0 R700Init, 492 of 492 instructions, 93.3%.
   Stuck: only the loop that picks the two pillars. The game has two pointers to no[] ($s1 for the store, $s2 a copy of it for the load of no[i], which it does load
   again behind the store) and makes sp + 0x20 anew in front of the inner loop; ours keeps one base in a register and copies it. All other registers follow from that.
   Excluded: i < 2 and i != 2, do / while / while (1), *p with p = &no[i] or p++ at the end, *q++ in the inner loop, the check or the whole draw as an inline function
   (with an int or a reference), 5 minutes of tools/permute.py. Next: the inline check with its own return value set in front of irand(). */
void R700Init() {
    Room() = new cR700;
    int i;
    cObj *obj[4];
    const char *name[] = {"light1", "light2", "light3", "light4"};
    for (i = 0; i < 4; i++) {
        obj[i] = scrArray.SearchScroll(name[i]);
        if (obj[i]) {
            obj[i]->m_ModelFlag |= cModel::MODEL_CLIP_OFF;
        }
    }
    g_RoomSave.getFree(FREE_ADD_ON) = 0;
    g_RoomSave.getFree(FREE_PILLAR_ON) = 0;
    getCockpit()->m_MiddleBoss.roomInit();
    g_SceAt.AtDataSet_exec(AT_EM, -1, (void *)taskEm, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_LIGHT, -1, (void *)taskEnterPyramid, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_MESS, -1, (void *)taskMess, 0, AREA_TRG_NONE);
    displayScrollLayer(LAYER_LIGHT, false);
    displayScrollLayer(LAYER_FIELD, true);
    g_CollScr.SetLayerCollEnable(LAYER_FIELD, true);
    displayScrollLayer(LAYER_BOSS, false);
    g_CollScr.SetLayerCollEnable(LAYER_BOSS, false);
    for (i = 0; i < AT_NUM; i++) {
        g_SceAt.SetEnable(i);
    }
    for (i = 0; i < PILLAR_NUM; i++) {
        displayScrollLayer(PillarLayer[i], false);
        g_CollScr.SetLayerCollEnable(PillarLayer[i], false);
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_LIGHT)) {
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_PILLAR_1)) {
            int no[2];
            g_RoomSave.getFree(FREE_BROKEN_FLAG) = 0;
            for (i = 0; i != 2; i++) {
                int *p = &no[i];
                int same;
                do {
                    same = 0;
                    *p = irand() % PILLAR_NUM;
                    for (int j = 0; j < i; j++) {
                        if (*p == no[j]) {
                            same = -1;
                        }
                    }
                } while (same == -1);
                switch (i) {
                case 0:
                    g_RoomSave.getFree(FREE_PILLAR_1) = no[0];
                    break;
                case 1:
                    g_RoomSave.getFree(FREE_PILLAR_2) = no[1];
                    break;
                }
            }
        }
        u32 flag = g_RoomSave.getFree(FREE_BROKEN_FLAG);
        for (i = 0; i < PILLAR_NUM; i++) {
            if (i != g_RoomSave.getFree(FREE_PILLAR_1) && i != g_RoomSave.getFree(FREE_PILLAR_2)) {
                bitOnTop(&flag, i);
                cOl0e *pillar = (cOl0e *)objbaseArray.SearchOM(PillarName[i]);
                if (pillar) {
                    pillar->setFake(true);
                }
            }
        }
        g_RoomSave.getFree(FREE_BROKEN_FLAG) = flag;
        g_SceAt.SetDisable(AT_LIGHT);
        g_SceAt.SetEnable(AT_MESS);
    } else {
        for (i = 0; i < PILLAR_NUM; i++) {
            cOl0e *pillar = (cOl0e *)objbaseArray.SearchOM(PillarName[i]);
            if (pillar) {
                pillar->setFake(true);
            }
        }
        g_SceAt.SetEnable(AT_LIGHT);
        g_SceAt.SetDisable(AT_MESS);
        displayScrollLayer(LAYER_LIGHT, true);
        const char *name[] = {"_p00", "_p01", "_p02", "_p03"};
        cObj *obj[4];
        for (i = 0; i < 4; i++) {
            obj[i] = scrArray.SearchScroll(name[i]);
            if (obj[i]) {
                *obj[i]->m_pPos = cVec(-7.0f, 45.0f, 49.35f);
            }
        }
        SetEffect(eEffDataType_1, eEffId_1, 0, 0, -1, (cObj *)0xFFFFFFFF);
    }
    getCockpit()->m_MiddleBoss.m_Flag &= ~cCockMiddleBoss::FLAG_SHOW;
    bitOff(Sys.m_Flag5ec, NO5EC_BOSS_AGAIN);
    if (bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_PILLAR_1) && !bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_BOSS_DEAD)) {
        bitOn(Sys.m_Flag5ec, NO5EC_BOSS_AGAIN);
        Sce()->taskExec(taskBoss, -1);
    } else {
        Sce()->taskExec(taskAddEm, -1);
        Sce()->taskExec(taskPillar, -1);
    }
    cOmBase *box = objbaseArray.SearchOM("omda");
    if (box) {
        box->m_DropItem = 0x908;
    }
}

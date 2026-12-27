/* r700 0x1378 taskLight, 502 of 502 instructions, 98.4%.
   Stuck: case 0, the address of obj ($s3, needs to be made just in front of the loop over SearchScroll; ours makes it at the start of the case and gives it $s4, so step + 1 gets $s3
   in place of $s4). Excluded: one i for the function, u32 i, a local or a pointer in the loop, step++ first or in the middle, *(obj + i), an inline function for this loop or
   for the moves, 5 minutes of tools/permute.py. It is gcse: the loops of the cases 2 to 6 have
   the same expression sp + 0x10, so it counts as known around the outer loop and goes up. In the game only loop.c takes it out, so there these loops (or case 0) reach obj in another way.
   Excluded for it: obj as a member of a struct, a reference or getter for the element, &obj[0], eight forms of the loop in case 0, ckFlag / onFlag. Next: name and obj in one struct. */
/* the scene in which the light comes down to the pyramid */
static void taskLight() {
    const char *name[] = {"_p00", "_p01", "_p02", "_p03"};
    cObj *obj[4];
    u8 step = 0;
    u8 no = g_RoomSave.getFree(FREE_PILLAR_NO);
    cVec pos(PillarPos[no]);
    cVec oldPos;
    bool isEnd = false;
    cVec move;
    cVec way(ZeroVec);
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Fade.start(0, FADE_NO_ZTEST | FADE_KEEP, FADE_BLEND_NORMAL, 0, 0xFF000000, 30);
    while (1) {
        switch (step) {
        case 0:
            if (Fade.isEnd()) {
                cOmBase *pillar = objbaseArray.SearchOM(PillarName[no]);
                if (pillar) {
                    ReleaseObj(pillar);
                }
                bitOn(Sys.m_Flag5ec, NO5EC_NO_ADD_EM);
                bitOn(Sys.m_Flag5ec, NO5EC_NO_PILLAR);
                for (int i = 0; i < 4; i++) {
                    obj[i] = scrArray.SearchScroll(name[i]);
                }
                move.set(0.0f, 0.25f, 0.0f);
                step++;
            }
            break;
        case 1:
            Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
            Sce()->setCam("A00");
            Snd.SeCall(SE_BLK_2, 255, -1, -1, 0, 0);
            step++;
            break;
        case 2:
            for (int i = 0; i < 4; i++) {
                if (obj[i]) {
                    *obj[i]->m_pPos += move;
                }
            }
            way += move;
            if (Sce()->isCamEnd()) {
                step++;
            }
            break;
        case 3:
            Fade.start(0, FADE_NO_ZTEST | FADE_KEEP, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
            step++;
            break;
        case 4:
            if (Fade.isEnd()) {
                for (int i = 0; i < 4; i++) {
                    if (obj[i]) {
                        obj[i]->m_pPos->y = 45.0f;
                    }
                }
                move.set(0.0f, 0.0f, 0.5f);
                way = ZeroVec;
                step++;
                Sce()->setCam("A01");
                Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
            } else {
                for (int i = 0; i < 4; i++) {
                    if (obj[i]) {
                        *obj[i]->m_pPos += move;
                    }
                }
            }
            break;
        case 5:
            for (int i = 0; i < 4; i++) {
                if (obj[i]) {
                    *obj[i]->m_pPos += move;
                }
            }
            way += move;
            if (way.z >= 70.0f) {
                way = ZeroVec;
                step++;
            }
            break;
        case 6:
            for (int i = 0; i < 4; i++) {
                if (obj[i]) {
                    *obj[i]->m_pPos = cVec(-7.0f, 45.0f, 49.35f);
                }
            }
            isEnd = true;
            SetEffect(eEffDataType_1, eEffId_2, 0, 0, -1, (cObj *)0xFFFFFFFF);
            Sce()->sleep(90);
            Sce()->endSoftEvent();
            ((pl00 *)Getplayer())->clearMotionCam(0, 1);
            KillEffect(eEffDataType_1, eEffId_2, eEspEraseMode_2);
            SetEffect(eEffDataType_1, eEffId_1, 0, 0, -1, (cObj *)0xFFFFFFFF);
            displayScrollLayer(LAYER_LIGHT, true);
            Snd.SeCall(SE_BLK_2, 256, &cVec(-7.0f, 0.5f, 49.35f).x, 0, 0);
            break;
        }
        if (isEnd) {
            break;
        }
        Sce()->sleep(1);
    }
    g_SceAt.SetEnable(AT_LIGHT);
    g_SceAt.SetDisable(AT_MESS);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_LIGHT;
    oldPos = *Getplayer()->getPos();
    Getplayer()->setPos(pos);
    SaveManager()->setCheckPoint(false, 0, 0);
    Getplayer()->setPos(oldPos);
    bitOff(Sys.m_Flag5ec, NO5EC_NO_ADD_EM);
    bitOff(Sys.m_Flag5ec, NO5EC_NO_PILLAR);
    Sce()->taskExec(taskAddEm, -1);
    Sce()->taskExec(taskPillar, -1);
    Sce()->exit();
}

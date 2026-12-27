/* 93.2% by the tool, but only registers differ, at 66 places: same length, same operations.
   Needs: pos in $s6, the second Quaternion / temporary at sp+0x100 in $s5; the four spilled values at sp+0x170 to 0x17C in another order.
   With `pos` in place of `p` everywhere it is 94.7% with one more copy of the address (daddu $s6, $s5) in front of the loop.
   Excluded: the order and the scope of the locals (pInfo, pHitObj, infoNum, objNum, lineNum), references for the two ends of a line, a pointer to pairs.
   Next idea: lreg.py for the pointer of pos; the names of the inline functions are in src/HideModelMgr.cpp. */
void HideModelMgr::move() {
    if (Sys.m_StopFlag[0] & 0x200000) {
        return;
    }
    showListed();
    ClearHiddenModelList();
    cPlBase *pPl = Getplayer();
    cVec pos[10];
    int lineNum;
    cVec *p = pos;
    if (CamManager.isCk_CamClass(1)) {
        pos[0] = *pPl->m_pPos;
        pos[0].y += 1.2f;
        cVec cam(CamManager.m_PlCamera.m_Pos);
        cam.y += 0.2f;
        cVec dir(cam - pos[0]);
        f32 length = sqrtf(dir.magnitudeSq());
        dir *= 1.0f / length;
        cVec side(dir.cross(cVec(V0101)).normalize());
        pos[1] = cam;
        pos[2] = pos[0];
        Quaternion q((cVec)V0101, -PI / 10.0f);
        pos[3] = pos[0] + q.Rotate(dir) * length / 1.4f;
        pos[4] = pos[0];
        q.SetRotationAxis(cVec(V0101), PI / 10.0f);
        pos[5] = pos[0] + q.Rotate(dir) * length / 1.4f;
        pos[6] = pos[0] + side * 0.35f * 1.0f;
        pos[7] = pos[1] + side * 0.45f * 1.0f;
        pos[8] = pos[0] - side * 0.35f * 1.0f;
        pos[9] = pos[1] - side * 0.45f * 1.0f;
        lineNum = 5;
    } else {
        pos[0] = CamWork()->m_Target;
        pos[1] = CamWork()->m_Pos;
        cVec dir(CamWork()->m_Pos - pos[0]);
        dir *= 1.0f / sqrtf(dir.magnitudeSq());
        dir = dir.cross(cVec(V0101)).normalize();
        pos[2] = pos[0] + dir * 0.5f * 1.0f;
        pos[4] = pos[0] - dir * 0.5f * 1.0f;
        pos[3] = pos[1] + dir * 0.5f * 1.0f;
        pos[5] = pos[1] - dir * 0.5f * 1.0f;
        lineNum = 3;
    }
    for (int i = 0; i < lineNum; i++) {
        AK_HIT_INFO *pInfo[8];
        cGameObj *pHitObj[8];
        u32 infoNum;
        u32 objNum;
        if (ChkLine(p[i * 2], p[i * 2 + 1], 0, 0, 7, 0, pInfo, 8, &infoNum, 0, 0, 0, false)) {
            for (u32 j = 0; j < infoNum; j++) {
                AKG_HIDE_MODEL *pModel = g_CollScr.getHideModel(pInfo[j]->m_HideNo);
                for (int k = 0; k < pInfo[j]->m_HideScrNum; k++) {
                    AKG_HIDE_MODEL *pScr = &pModel[k];
                    if (pScr->m_NameLow == 0) {
                        cObj *pObj = pScr->m_pObj;
                        if (pObj && add(pObj)) {
                            hideModel(pObj);
                        }
                    }
                }
                pModel += pInfo[j]->m_HideScrNum;
                for (int k = 0; k < pInfo[j]->m_HideObjNum; k++) {
                    for (cObjBase **ppObj = objbaseArray.begin(); ppObj < objbaseArray.end(); ppObj++) {
                        if (isGameObj(*ppObj)) {
                            cGameObj *pObj = (cGameObj *)*ppObj;
                            if (pObj->m_SaveName == pModel[k].m_Name) {
                                bitOn(pObj->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_1);
                            }
                        }
                    }
                }
            }
        }
        if (ChkLine(p[i * 2], p[i * 2 + 1], 0, 0, 7, 0, 0, 0, 0, pHitObj, 8, &objNum, false)) {
            for (u32 j = 0; j < objNum; j++) {
                cOmBase *pOm = (cOmBase *)pHitObj[j];
                if (pOm && isIdInRange(pOm->m_Id, OBJ_ID_OM, OBJ_ID_EF) && bitTest(pOm->m_OmFlag, cOmBase::OM_FLAG_HIDE)) {
                    bitOn(pOm->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_1);
                }
            }
        }
    }
    for (cObjBase **ppObj = objbaseArray.begin(); ppObj < objbaseArray.end(); ppObj++) {
        if (isGameObj(*ppObj)) {
            cGameObj *pObj = (cGameObj *)*ppObj;
            if (bitTest(pObj->m_GameObjFlag, cGameObj::GAMEOBJ_HIDE) && pObj->m_Box.isHitLine(pObj->m_Mtx, pos, lineNum)) {
                bitOn(pObj->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_1);
            }
        }
    }
}

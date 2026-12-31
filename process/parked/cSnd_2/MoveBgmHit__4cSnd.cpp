/* needs fpu.h (is in the file) */
/* MoveBgmHit__4cSnd: 95.21%, but nearer than the older 98.29%: all is right except that hit + 1 and i + 1 have each other's register ($s5, $s6). The same with and without -mvu0-use-vf0-vf15.
   Cause, measured: the pass gcse gives registers in the order of its table, place = (13258 + r + c) mod 265 for `register r + c` (tools/gcse.py). hit is r135; it has to be r149 or higher, then the function MATCHES:
   with 14 to 19 unused `int` at the top it does (13 are not enough). They are not in the text below, nobody would write them. So the game has 14 more variables or temporaries in front of `hit`.
   Tried: all locals that are used once declared at the top, with `p` (12), also with isFlag(Sys.m_Flag5e4[0], 0x20000000) as elsewhere in the file; inline functions for the flag, for m_VolEnd / m_VolAdd and for the version: not enough,
   the last one changes code. The first loop has to count hit++, i++; one hit and one i for both loops. Next: more small inline functions in the part before `hit`. */
void cSnd::MoveBgmHit() {
    m_OldBgmAttr = m_BgmAttr;
    m_SuspendFlag = m_SuspendFlag2;
    m_BgmAttr = m_BgmDefAttr;
    m_VolEnd[0] = m_DefVol;
    m_VolAdd[0] = m_DefVolAdd;
    if (!m_pBgmHead) {
        return;
    }
    if (strcmp(m_pBgmHead->m_Name, "BMH") != 0) {
        m_pBgmHead = 0;
        return;
    }
    if (m_pBgmHead->m_Version != 1.3f) {
        m_pBgmHead = 0;
        return;
    }
    if (Sys.m_Flag5e4[0] & 0x20000000) {
        return;
    }
    cPlBase *pl = Getplayer();
    if (!pl) {
        return;
    }
    BGM_HIT *hit = m_pBgmHead->m_Hit;
    int num = m_pBgmHead->m_HitNum;
    if (num == 0) {
        return;
    }
    int group = 0; /* the bits of those where the player is */
    int i;
    for (i = 0; i < num; hit++, i++) {
        if (!hit->HitCheck(*pl->m_pPos, 1)) {
            if (hit->m_State & BGM_HIT::STATE_IN) {
                hit->m_State = BGM_HIT::STATE_LEAVE;
            } else {
                hit->m_State = 0;
            }
        } else {
            if (hit->m_State & BGM_HIT::STATE_IN) {
                hit->m_State = BGM_HIT::STATE_IN;
            } else {
                hit->m_State = BGM_HIT::STATE_IN | BGM_HIT::STATE_ENTER;
            }
            if (hit->m_Kind == BGM_HIT::KIND_DISTANCE && hit->m_Group) {
                group |= 1 << hit->m_Group;
            }
        }
    }
    hit = m_pBgmHead->m_Hit;
    for (i = 0; i < num; hit++, i++) {
        switch (hit->m_Kind) {
        case BGM_HIT::KIND_ATTR:
            if (!hit->isOut()) {
                switch (hit->m_BgmNo) {
                case BGM_HIT::ATTR_SET:
                    SetBgmAttr(1 << hit->m_Blk, 0.0f);
                    break;
                case BGM_HIT::ATTR_ADD:
                    AddBgmAttr(1 << hit->m_Blk);
                    break;
                case BGM_HIT::ATTR_CLEAR:
                    ClearBgmAttr(1 << hit->m_Blk);
                    break;
                }
            }
            break;
        case BGM_HIT::KIND_DEF_ATTR:
            if (!hit->isOut()) {
                switch (hit->m_BgmNo) {
                case BGM_HIT::ATTR_SET:
                    SetBgmDefAttr(1 << hit->m_Blk, 0.0f);
                    break;
                case BGM_HIT::ATTR_ADD:
                    AddBgmDefAttr(1 << hit->m_Blk);
                    break;
                case BGM_HIT::ATTR_CLEAR:
                    ClearBgmDefAttr(1 << hit->m_Blk);
                    break;
                }
                SetBgmAttr(m_BgmDefAttr, 0.0f);
            }
            break;
        case BGM_HIT::KIND_VOL:
            if (!hit->isOut()) {
                SetVol(0, hit->m_Vol, hit->m_VolAdd);
            }
            break;
        case BGM_HIT::KIND_LEVEL:
            if (hit->m_State & BGM_HIT::STATE_ENTER) {
                SetBgmLevel(hit->m_Blk, (eBgmReqNo)hit->m_BgmNo, hit->m_Level, hit->m_LevelTime);
            } else if (hit->m_State & BGM_HIT::STATE_LEAVE) {
                SetBgmLevel(-1, BGM_REQ_ROOM, -1, 0.0f);
            }
            break;
        case BGM_HIT::KIND_START:
            if (hit->m_State & BGM_HIT::STATE_ENTER) {
                cBgm *bgm = GetFreeBgm();
                if (bgm) {
                    bgm->Start(hit->m_Blk, hit->m_BgmNo, cBgm::KIND_EVENT, 0xFFFFFFFF, 0, 0);
                }
            }
            break;
        case BGM_HIT::KIND_HIT:
            if (hit->m_State & BGM_HIT::STATE_ENTER) {
                BgmHitBeSet(hit->m_On, hit->m_Blk);
            }
            break;
        case BGM_HIT::KIND_DISTANCE: {
            cBgm *bgm = SearchBgm(hit->m_Blk, hit->m_BgmNo);
            if (hit->m_State & (BGM_HIT::STATE_IN | BGM_HIT::STATE_ENTER)) {
                int now = 0;
                if (!bgm) {
                    bgm = GetFreeBgm();
                    bgm->Start(hit->m_Blk, hit->m_BgmNo, cBgm::KIND_EVENT, 0xFFFFFFFF, 1, 0);
                    bgm->setOutVol(0.0f, -1);
                }
                if (hit->m_State & BGM_HIT::STATE_ENTER) {
                    if (hit->m_IsAlone) {
                        for (cBgm *p = m_pBgmTop; p; p = p->m_pNext) {
                            if (p != bgm) {
                                p->m_Flag |= 0x4000;
                                if (p->m_Step != cBgm::STEP_FADE_OUT) {
                                    p->FadeOut(hit->m_FadeTime);
                                }
                            }
                        }
                    }
                    bgm->FadeIn(hit->m_FadeTime);
                    now = 1;
                }
                f32 dist = 1000000.0f;
                cVec pos0;
                cVec pos1;
                cVec ear;
                int shape = hit->m_Shape;
                if (shape == BGM_HIT::SHAPE_AREA) {
                    switch (hit->m_Flag & cSceHitArea::KIND_MASK) {
                    case cSceHitArea::KIND_QUAD: {
                        shape = BGM_HIT::SHAPE_LINE;
                        f32 x = 0.0f;
                        f32 z = 0.0f;
                        for (int j = 0; j < 4; j++) {
                            x += hit->m_Corner[j].x;
                            z += hit->m_Corner[j].z;
                        }
                        pos0.set(x, hit->m_Low, z, 1.0f);
                        pos1.set(x, hit->m_High, z, 1.0f);
                        break;
                    }
                    case cSceHitArea::KIND_CIRCLE:
                        shape = BGM_HIT::SHAPE_LINE;
                        pos0.set(hit->m_Center.x, hit->m_Low, hit->m_Center.z, 1.0f);
                        pos1.set(hit->m_Center.x, hit->m_High, hit->m_Center.z, 1.0f);
                        break;
                    case cSceHitArea::KIND_SPHERE:
                        shape = BGM_HIT::SHAPE_POINT;
                        pos0.set(hit->m_Center.x, hit->m_Low, hit->m_Center.z, 1.0f);
                        break;
                    }
                } else {
                    pos0.set(hit->m_Pos0[0], hit->m_Pos0[1], hit->m_Pos0[2], 1.0f);
                    pos1.set(hit->m_Pos1[0], hit->m_Pos1[1], hit->m_Pos1[2], 1.0f);
                }
                switch (hit->m_Ear) {
                case BGM_HIT::EAR_CAMERA:
                    ear = CamWork()->m_Pos;
                    break;
                case BGM_HIT::EAR_PLAYER:
                    ear = *pl->m_pPos;
                    break;
                }
                switch (shape) {
                case BGM_HIT::SHAPE_LINE:
                    dist = GetDistCalcPointSegment(pos0, pos1, ear, 0);
                    break;
                case BGM_HIT::SHAPE_POINT:
                    pos0 = pos0 - ear;
                    dist = fpuSqrt(pos0.magnitudeSq());
                    break;
                }
                f32 vol = 1.0f - dist / hit->m_Radius + hit->m_AddVol;
                if (vol <= 0.0f) {
                    vol = 0.01f;
                }
                if (vol > 1.0f) {
                    vol = 1.0f;
                }
                bgm->setMasterVol(vol, now);
            } else if (hit->m_State & BGM_HIT::STATE_LEAVE) {
                int bit = 1 << hit->m_Group;
                if (group & bit) {
                    break;
                }
                if (hit->m_IsAlone) {
                    for (cBgm *p = m_pBgmTop; p; p = p->m_pNext) {
                        if (p != bgm && (p->m_Flag & 0x4000)) {
                            p->ClearFlag(0x4000);
                            if (!(p->m_Flag & cBgm::FLAG_HOLD) && p->m_Step != cBgm::STEP_FADE_OUT) {
                                p->FadeIn(hit->m_FadeTime);
                            }
                        }
                    }
                }
                if (bgm) {
                    bgm->clearFlag(8);
                    bgm->FadeOut(hit->m_FadeTime);
                }
            }
            break;
        }
        case BGM_HIT::KIND_SUSPEND:
            if (!hit->isOut()) {
                if (hit->m_On == true) {
                    bitOnTop(&m_SuspendFlag, hit->m_Blk);
                } else {
                    bitOffTop(&m_SuspendFlag, hit->m_Blk);
                }
            }
            break;
        }
    }
}

/* 91.8%, only registers: the address of m_StePan[trk % 2] stands in $a0 in the game and in $a1 here, the three values of m_SteVol, m_SrdVol, m_StePan behind it change with it ($a1, $v1, $a1 in the game).
   The order of all stores is right (m_Free in the order 1, 0, 3, 2, as in SdeSsqNotePlay). Excluded: trk & 1, a local for the index or for the array, all 120 orders of the five statements from m_Attr to m_SrdDir
   (m_SrdDir or m_SteVol in front of m_Attr gives the right registers, but moves that store), 5 minutes of tools/permute.py. Next: a local for 0x17, as in SdeSsqNotePlay. */
int SdeStrTrkPlay(SDE_STR_WORK *work, SDE_STR_TBL *tbl, unsigned int trk) {
    work->m_TrkId[trk] = SdeSndIdGet();
    SDE_ISS_REQ *req = SdeIssReqGet();
    if (req == 0) {
        return -1;
    }
    req->m_BeFlag = 1;
    req->m_SndId = work->m_TrkId[trk];
    req->m_OwnerId = work->m_SndId;
    req->m_Type = work->m_Type;
    req->m_Kind = SDE_KIND_STR;
    req->m_Ctrl = -1;
    req->m_Time = 0;
    req->m_OwnerNo = work->m_No;
    req->m_OwnerTrk = trk;
    req->m_SsqFlag = 0;
    req->m_SteVol = work->m_OutSteVol[trk / 2];
    req->m_SrdVol = work->m_OutSrdVol[trk / 2];
    req->m_Pan = work->m_StePan[trk % 2];
    req->m_Pitch = 0;
    req->m_Tbl.m_BlkNo = -1;
    req->m_Tbl.m_ReqNo = -1;
    req->m_Tbl.m_SmpNo = -1;
    req->m_Tbl.m_ChNo = tbl->m_ChNo + trk;
    req->m_Tbl.m_ChMax = 0;
    req->m_Tbl.m_Prio = 127;
    req->m_Tbl.m_SrdType = 0;
    req->m_Tbl.m_SetFlag = 0;
    if (work->m_Flag & SDE_STR_TBL::FLAG_EFX) {
        req->m_Tbl.m_Flag = 1;
    } else {
        req->m_Tbl.m_Flag = 0;
    }
    req->m_Tbl.m_Attr = 0x17;
    req->m_Tbl.m_SteVol = work->m_SteVol;
    req->m_Tbl.m_SrdVol = work->m_SrdVol;
    req->m_Tbl.m_StePan = work->m_StePan[trk % 2];
    req->m_Tbl.m_SrdDir = 0;
    req->m_Tbl.m_PitchMin = 0;
    req->m_Tbl.m_PitchMax = 0;
    req->m_Tbl.m_PitchAdd = 0;
    req->m_Tbl.m_Curve = -1;
    req->m_Tbl.m_Free[1] = 0;
    req->m_Tbl.m_Free[0] = 0;
    req->m_Tbl.m_Free[3] = 0;
    req->m_Tbl.m_Free[2] = 0;
    return 0;
}

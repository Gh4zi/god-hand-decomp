/* InitRoom__4cSnd: 96.38%, with and without -mvu0-use-vf0-vf15. Registers only: the address of "TS" gets $s3, needs $s4; the pointer to m_VolEnd the other way round.
   Cause, measured: the pass gcse sorts its table by the NAME of the label of "TS". Ours is $LC16; this text matches with $LC3 to $LC9 and with $LC30 to $LC34 (tried with 0 to 23 more strings in front). The strings in front are
   the 16 that the game has too, so in the game 14 to 18 more constants with a label stood in front of it. The 15 rows of enemy numbers fit that number: as `(int *)(int[]){ .. }` in SeIdTbl they take 15 labels, but the
   compiler then puts them into .rodata, and the game has them in .data. Next: a form of the rows that takes labels and lies in .data. Excluded: more instructions or variables in the function (20), other orders of the stores. */
void cSnd::InitRoom() {
    int memSize = 0xC8000;
    SetBgmHead(Sys.m_pRoomData);
    SetSeHead(Sys.m_pRoomData);
    int efxNo = 0;
    if (m_pSeHead) {
        if (m_pSeHead->m_Version == 1.1f) {
            memSize = m_pSeHead->m_MemSize;
            efxNo = m_pSeHead->m_EfxNo;
        } else {
            m_pSeHead = 0;
        }
    }
    SetEfx(efxNo);
    int size = 0xFFFC0;
    if (SndEfxTbl[m_EfxNo][1].m_Type != 0) {
        size = 0xDFFC0 - SdeEfxSizeGet(SndEfxTbl[m_EfxNo][1].m_Type);
    } else {
        size -= SdeEfxSizeGet(SndEfxTbl[m_EfxNo][0].m_Type);
    }
    SpuHeapHigh.Create(0x100000, size);
    SpuHeapRoom.Create(&SpuHeapHigh, memSize);
    if (!SeFileLoad(2, Sys.m_RoomNo)) {
        SeFileLoad(2, 0x100);
    }
    while (!SeDataLoadCk(2)) {
        taskSleep(1);
    }
    u32 *data = SearchData(Sys.m_pRoomData, "TS", 0);
    m_pSescrData = data;
    SetSescr(data);
    m_DefVol = 1.0f;
    m_DefVolAdd = this->GetBgmVolAdd();
    for (int i = 0; i < VOL_NUM; i++) {
        m_Vol[i] = m_VolEnd[i] = m_DefVol;
        m_VolAdd[i] = m_DefVolAdd;
    }
    m_LevelBlk = -1;
    m_LevelNo = -2;
    m_Level = -1;
}

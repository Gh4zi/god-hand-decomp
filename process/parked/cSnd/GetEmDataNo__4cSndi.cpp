/* GetEmDataNo__4cSndi: 63 to 69%. The game copies the number twice (daddu $s0,$a1; daddu $s3,$s0; $s0 is not read again) and has `slt $v1,$zero,$v0; movn`:
   a bool for "larger than 0" gives the slt and the movn, one copy (and the nop in front of the loop) is missing.
   Excluded: ? :, if with 0 < seId, an inline function that gives the number. Next idea: who else calls GetSeId and tests its result (SeCall with an object does it with a branch). */
int cSnd::GetEmDataNo(int id) {
int want = id; int seId = GetSeId(want); bool is = seId > 0; if (is) want = seId;
    for (u32 i = 0; i < EM_DATA_MAX; i++) {
        if (GetSeData(EmDataNo[i])->IsFree() != 1 && GetSeData(EmDataNo[i])->m_Id == want && GetSeData(EmDataNo[i])->IsRelease() != 1) {
            return EmDataNo[i];
        }
    }
    return -1;
}

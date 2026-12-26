/* SeDataLoad__4cSnd6eObjId: 94%, 8 versions. One jump is a bnel, needs a bnez; Excluded: early returns for each test, the number passed without seId, no = -1 in front of the return; the last returns are joined another way. */
int cSnd::SeDataLoad(eObjId id) {
    if (Sys.m_Flag5e4[0] & 0x20000000) {
        return -1;
    }
    if ((u32)(id - 0x200) < 0xFF) {
        if (GetEmDataNo(id) == -1) {
            int no = GetFreeEmDataNo();
            if (no != -1) {
                int seId = GetSeId(id);
                return GetSeData(no)->Load(no, seId) ? no : -1;
            }
        }
    }
    return -1;
}

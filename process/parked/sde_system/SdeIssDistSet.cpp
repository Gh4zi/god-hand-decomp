/* MATCH. It waits only for the literals: with it the file is complete and its .rodata has to fit.
   The game has 0x30 bytes there: "bad_alloc" (`#include <new>` first), the table of a switch, "4cAdx". With <new> ours has 0x50: also the virtual table of cAdx (0x18 bytes in front of its name) and its padding, which the game has not here.
   Next: where the virtual table of cAdx lies in the game; the start and end functions for `Sde_player` (_GLOBAL_$I$, _GLOBAL_$D$) are compared at the same time. */
int SdeIssDistSet(SDE_ISS_TBL *tbl, short dist) {
    short val;
    int ret;

    SDE_ISS_HED *iss = &Sde_iss_hed[tbl->m_BlkNo];
    if (iss->m_pCurve == 0) {
        return 0;
    }
    if (tbl->m_Attr & SDE_ISS_TBL::ATTR_NO_DIST) {
        return 0;
    }
    ret = SdeCurveVolGet(dist, tbl, &val);
    if (ret == -1) {
        return -1;
    }
    if (ret == 0) {
        tbl->m_SrdVol = tbl->m_SteVol = tbl->m_SteVol * val / 127;
    }
    ret = SdeCurvePitchGet(dist, tbl, &val);
    if (ret == -1) {
        return -1;
    }
    if (ret == 0) {
        tbl->m_PitchAdd = val;
    }
    return 0;
}

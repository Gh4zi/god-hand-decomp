#include "esp19.h"
#include "dbEffErr.h"
#include "include_asm.h"
#include "vec.h"

cVec s_Sample; /* GUESS: the name */
extern bool s_IsUsed; /* an effect of this kind has moved */
extern bool D_003C3BB0;
extern int D_003C3BB4;
extern int D_0061B674;
/* the same variable for code that reads members again behind it. GUESS: the name */
inline int &SampleParam() { return D_0061B674; }

int esp19::setup(tagEFF_PARAM *pParam) {
    m_EffType = (u8)m_pEst->m_ParamI[0];
    m_EffNo = (u8)m_pEst->m_ParamI[1];
    SampleParam() = m_pEst->m_ParamI[2];
    EST_FILE *pEst = EspSys.getEst(m_EffType, m_EffNo + 1);
    if (!pEst) {
        printEffErr(this, "esp19:EFF_NO[%d:%d] invalid ", m_EffType, m_EffNo);
        return 0;
    }
    if (pEst->m_Magic != EST_MAGIC) {
        printEffErr(this, "esp19:EFF_NO[%d:%d] invalid EST data(old version?)", m_EffType, m_EffNo);
        return 0;
    }
    D_003C3BB0 = false;
    D_003C3BB4 = 0;
    D_0061B674 = 0;
    s_IsUsed = false;
    return 1;
}

INCLUDE_ASM(update__5esp19);

void esp19::Trans() {
}

INCLUDE_ASM(func_002F1758);

bool isEsp19Used() {
    return s_IsUsed;
}

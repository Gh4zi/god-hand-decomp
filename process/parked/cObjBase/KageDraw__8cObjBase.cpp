/* 73.8% with the present headers, ours 601, the game 606 instructions; 5 variants of the whole function so far, the structure and all constants are right.
   Stuck: 1. the counter `no` of the shadow list starts as `li -1; sll 3` in the game, ours folds it to -8 (one more use or a type is missing);
   2. the limit of alpha: the game keeps x, x or 0, and the result in three registers (mov.s; bc1f), ours joins them;
   3. the temporaries of `start + dir * length`: the game copies B0 to A0 and builds the sum in B0 again; `lerp` for the place decided the same thing further down (+11%).
   Excluded: order of alpha, size, pos.y; isHit before alpha; an inline for start + dir * length (worse); lerp for alpha and size changes nothing.
   KageDir (main 0x61a920, .bss, 16 bytes) has no name in config/symbols yet and nothing writes it: it needs the line when this lands. */
#include "cObjBase.h"
#include "Sys.h"
#include "bit.h"
#include "cCamera.h"
#include "cCollisionScroll.h"
#include "cOtManager.h"
#include "cParts.h"
#include "obb.h"
#include "objId.h"
#include "range.h"
#include "worldLight.h"
/* GUESS: the names of these two */
static inline int isKageSimple(cObjBase *obj) {
    if (!(obj->field_0x4a8 & 0x20000000)) {
        cVec diff = CamWork()->m_Pos - *obj->m_pPos;
        if (diff.magnitudeSq() >= 100.0f) {
            return 1;
        }
    }
    return 0;
}

static inline int limitNo(int no, int min, int max) {
    no = no < min ? min : no;
    return no < max ? no : max;
}

/* GUESS: the name; from here the light falls on the shadow of a man. Nothing sets it */
extern cVec KageDir;

static inline cVec lerp(const cVec &a, const cVec &b, f32 rate) { return a + (b - a) * rate; }
void cObjBase::KageDraw() {
    if (stopCk(9)) {
        return;
    }
    if (field_0x4a8 < 0 || (m_ModelFlag & MODEL_NO_CLIP_OUT) || m_Color.w <= 0.3f || m_pShadowData == 0 || m_pKageWork == 0) {
        return;
    }
    GP_KAGE_WORK *pWork = &m_pKageWork[Sys.m_FrameNo & 1];
    int isEnd = 0;
    int num = 0;
    cParts *pParts = 0;
    cVec posOld;
    cVec pos = *m_pPos;
    f32 alpha = 1.0f;
    f32 size = 1.0f;
    f32 alphaOld;
    f32 sizeOld;
    int isHitOld = 1;
    int isHit = 1;
    Quaternion rotOld;
    Quaternion rot(V0001[0], V0001[1], V0001[2], V0001[3]);
    cVec dir = KageDir.normalize();
    f32 scale = sqrtf(m_Scale.magnitudeSq());
    f32 length = scale * 1.3f;
    if (!isKageSimple(this)) {
        GP_KAGE_WORK::QUAD *pQuad = pWork->quad;
        int no = -1;
        for (int i = 0; i < GP_KAGE_WORK::QUAD_NUM; i++, pQuad++) {
            if (num <= 0) {
                no++;
                isHitOld = isHit;
                num = m_pShadowData[no].m_Num;
                posOld = pos;
                rotOld = rot;
                alphaOld = alpha;
                sizeOld = size;
                if (m_pShadowData[no].m_PartsNo == _COBJBASE_SHADOWDATA::PARTS_END) {
                    isEnd = 1;
                } else {
                    pParts = getParts(m_pShadowData[no].m_PartsNo);
                }
                if (pParts == 0) {
                    isEnd = 1;
                }
                cVec start;
                if (pParts) {
                    start = cVec(pParts->m_Mtx.m[3][0], pParts->m_Mtx.m[3][1], pParts->m_Mtx.m[3][2]);
                    pos = start + dir * length;
                }
                cVec normal;
                if (bitCk(Sys.m_StopFlag, 12) || (!isEnd && ChkLine(start, pos, &pos, &normal, 2, 0, 0, 0, 0, 0, 0, 0, true))) {
                    if (bitCk(Sys.m_StopFlag, 12)) {
                        cVec up(*(const cVec *)V0101);
                        LinePlane(start, pos, up, *m_pPos, &pos);
                    }
                    isHit = 1;
                    cVec up(*(const cVec *)V0101);
                    rot.SetVectorRotation(up, normal);
                    f32 rate = limit2(1.0f - (start.y - pos.y) / length, 0.0f, 1.0f);
                    pos.y += 0.02f;
                    size = m_pShadowData[no].m_Size * scale;
                    alpha = m_pShadowData[no].m_Alpha * rate * World_light_work.m_ShadowColor.x * m_Color.w;
                } else {
                    isHit = 0;
                }
            }
            num--;
            if (!isEnd && isHit == 1 && isHitOld == isHit) {
                f32 rate = (f32)num / m_pShadowData[no].m_Num;
                Quaternion r;
                r.Interpolate(rot, rotOld, rate);
                f32 a = limit2(alpha + (alphaOld - alpha) * rate, 0.0f, 128.0f);
                cVec p = lerp(pos, posOld, rate);
                setKageQuad(pQuad, p, r, (u8)a, (size + (sizeOld - size) * rate) * 0.5f);
            } else {
                clearKageQuad(pQuad);
            }
        }
    } else {
        cVec hit;
        cVec ofs(0.0f, -length, 0.0f);
        int i = 0;
        GP_KAGE_WORK::QUAD *pQuad = m_pKageWork[Sys.m_FrameNo & 1].quad;
        if (ChkLine(*m_pPos, *m_pPos + ofs, &hit, &field_0x460, 2, 0, 0, 0, 0, 0, 0, 0, true)) {
            field_0x470 = hit.y;
            f32 rate = limit2(1.0f - (hit.y - m_pPos->y) / length, 0.0f, 1.0f);
            f32 a = limit2(rate * 128.0f * World_light_work.m_ShadowColor.x * m_Color.w, 0.0f, 128.0f);
            cVec up(*(const cVec *)V0101);
            rot.SetVectorRotation(up, field_0x460);
            setKageQuad(pQuad, hit, rot, (u8)a, scale * 0.55f);
            pQuad++;
            i++;
        }
        for (; i < GP_KAGE_WORK::QUAD_NUM; i++) {
            clearKageQuad(pQuad);
            pQuad++;
        }
    }
    int otNo = m_OtNo + m_OtOffset + 0x34;
    OtManager.add(OT_TYPE_2, limitNo(otNo, 1, 0x3FE), pWork);
}

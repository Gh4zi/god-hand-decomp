/* 88.24%, 493 instructions against 491: the logic is right, registers of the loop over the lights are left.
   Stuck: which constants of that loop (about 262 instructions) are taken out (tools/loops.py). The game keeps the high half of the address of FLT_MAX in $fp
   and makes the addresses of s_CameraRotMtx and sp+0x70 at each use; here it is the other way round: the constant (life 2, savings 2) misses the
   limit of the second pass by a few instructions, so the loop is perhaps a little shorter in the source, or a constant more is taken out in front of it.
   Proven: both tests `isFlag(..) == true` (one alone is folded), the third switch arm TYPE_OFF with an empty body, `i` of its own in the loop behind count.
   Without effect: other spellings of the constructors, of the square root, of the comparisons. Next: an inline function for the power of a light, or for its place.
   #define FLT_MAX 3.40282347e+38f; it stands in .rodata at 0x41ea88. */
/* turns a light with the camera, in selectLight */
static cMatrix s_CameraRotMtx;

void cModel::selectLight(cWorldLight *pWork) {
    if (m_ModelFlag & MODEL_NO_CLIP_OUT) {
        return;
    }
    for (int i = 0; i < 3; i++) {
        m_LightNo[i] = 0xFF;
    }
    int num = pWork->getLightNum();
    f32 powers[3] = {0.0f, 0.0f, 0.0f};
    cVec poses[3];
    LIGHT_DATA_TBL *highlight = NULL;
    LIGHT_ANIM *highlightAnim = NULL;
    LIGHT_DATA_TBL *shadow = NULL;
    LIGHT_ANIM *shadowAnim = NULL;
    f32 minPower = -1.0f;
    f32 highlightPower = -1.0f;
    f32 shadowPower = -1.0f;
    int minNo = 0;
    for (int i = 0; i < num; i++) {
        LIGHT_DATA_TBL *light = pWork->getLight(i);
        if (light->m_Type == LIGHT_DATA_TBL::TYPE_NONE) {
            break;
        }
        if (!light->field_0x4c[1] && light->field_0x4c[0] != m_LightAreaNo) {
            continue;
        }
        if (!(light->m_Flag & LIGHT_DATA_TBL::FLAG_PARTS)) {
            if (!(light->m_Flag & m_IdFlag)) {
                continue;
            }
        } else if (light->m_pObj != this) {
            continue;
        }
        cVec pos(light->m_Pos);
        if (light->m_Flag & LIGHT_DATA_TBL::FLAG_OFFSET) {
            cParts *parts = getParts(0);
            if (light->m_Flag & LIGHT_DATA_TBL::FLAG_CAMERA) {
                cVec rot(pCamWork->m_Rot);
                cVec trans(parts ? (const cVec &)parts->getWorldTranslation() : *(const cVec *)V0001);
                MtxInitRotVec(s_CameraRotMtx, rot, 0);
                sceVu0ApplyMatrix(pos.v, s_CameraRotMtx.m, pos.v);
                vu0AddVectorXYZ(pos.v, trans.v);
            } else {
                sceVu0ApplyMatrix(pos.v, parts->m_Mtx.m, pos.v);
            }
        }
        f32 power = 0.0f;
        switch (light->m_Type) {
        case LIGHT_DATA_TBL::TYPE_DIR:
        case LIGHT_DATA_TBL::TYPE_POINT: {
            f32 sq = (*m_pPos - pos).magnitudeSq();
            power = 1.0f / (light->field_0x40 * sq + light->field_0x44 * fpuSqrt(sq)) + light->field_0x48;
            break;
        }
        case LIGHT_DATA_TBL::TYPE_SUN:
            power = FLT_MAX;
            break;
        case LIGHT_DATA_TBL::TYPE_OFF:
            break;
        default:
            power = 0.0f;
            break;
        }
        if (light->m_Flag & LIGHT_DATA_TBL::FLAG_ALWAYS) {
            power = FLT_MAX;
        }
        if (isFlag(light->m_Flag, LIGHT_DATA_TBL::FLAG_HIGHLIGHT) == true) {
            if ((m_TransFlag & TRANS_HIGHLIGHT) && highlightPower < power) {
                highlightPower = power;
                pWork->m_HighlightDir = pos;
                highlight = light;
                if (light->m_Flag & LIGHT_DATA_TBL::FLAG_ANIM) {
                    highlightAnim = pWork->getAnim(i);
                }
            }
        } else if (isFlag(light->m_Flag, LIGHT_DATA_TBL::FLAG_SHADOW) == true) {
            if (shadowPower < power) {
                shadowPower = power;
                pWork->m_ShadowDir = pos;
                shadow = light;
                if (light->m_Flag & LIGHT_DATA_TBL::FLAG_ANIM) {
                    shadowAnim = pWork->getAnim(i);
                }
            }
        } else if (minPower < power) {
            powers[minNo] = power;
            m_LightNo[minNo] = i;
            poses[minNo] = pos;
            minPower = power;
            for (int j = 0; j < 3; j++) {
                if (m_LightNo[j] == 0xFF || powers[j] < minPower) {
                    minPower = powers[j];
                    minNo = j;
                }
            }
        }
    }
    int count = 0;
    for (int i = 0; i < 3; i++) {
        if (m_LightNo[i] != 0xFF) {
            LIGHT_DATA_TBL *light = pWork->getLight(m_LightNo[i]);
            LIGHT_ANIM *anim = NULL;
            if (light->m_Flag & LIGHT_DATA_TBL::FLAG_ANIM) {
                anim = pWork->getAnim(m_LightNo[i]);
            }
            calcLight(light, anim, poses[i], pWork->m_LightDir[count], pWork->m_LightColor[count], pWork, powers[i]);
            count++;
        }
    }
    for (int i = count; i < 3; i++) {
        pWork->m_LightColor[i].set(0.0f, 0.0f, 0.0f);
    }
    if (m_TransFlag & TRANS_HIGHLIGHT) {
        if (highlight) {
            calcLight(highlight, highlightAnim, pWork->m_HighlightDir, pWork->m_HighlightDir, pWork->m_HighlightColor, pWork, highlightPower);
        } else {
            f32 maxPower = -1.0f;
            int maxNo = 0;
            for (int i = 0; i < 3; i++) {
                if (maxPower < powers[i]) {
                    maxPower = powers[i];
                    maxNo = i;
                }
            }
            if (m_LightNo[maxNo] != 0xFF) {
                highlightAnim = pWork->getAnim(m_LightNo[maxNo]);
            }
            calcLight(pWork->getLight(m_LightNo[maxNo]), highlightAnim, poses[maxNo], pWork->m_HighlightDir, pWork->m_HighlightColor, pWork, powers[maxNo]);
        }
    }
    if (shadow) {
        calcLight(shadow, shadowAnim, pWork->m_ShadowDir, pWork->m_ShadowDir, pWork->m_ShadowColor, pWork, shadowPower);
    } else {
        pWork->m_ShadowDir.set(-0.16f, -0.95f, -0.26f);
        pWork->m_ShadowColor.set(0.5f, 0.5f, 0.5f, 1.0f);
    }
}

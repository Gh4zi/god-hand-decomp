/* 90.3%, 403 of 401 instructions; needs the includes cObjBaseArray.h, fpu.h, memory.h, mtx.h, objId.h. One decision is left, all other rows follow from it:
   the second run of the loop pass takes the address of the temporary of the first statement (sp + 0x80, life 5) out of the loop, the game leaves it there
   and takes only 6.0f (life 5), 1.0f (life 6) and the mask of offFlag() out. It moves when 64 * life >= instructions of the loop: ours 294 (327 in the first run).
   So the game has 321 to 384 instructions there, and 6.0f a life of 6 or more; about 27 instructions that vanish later are missing.
   permute.py confirms it: any senseless code that makes the loop longer gives 96.3%.
   Proven: offFlag(HIDE) for both arrows (show() leaves the mask inside), the tests of the id on `base`, the division by 2.5f as a statement of its own.
   Excluded (rows get worse): bool functions for the test of the four marks (315), of the id (299), of the two marks (299), a pointer to the mark (386 in all). */
void cCockRader::move() {
    int num = 0;
    cVec dir;
    cVec diff;
    cVec ang;
    f32 mtx[4][4];

    m_pPlayer = Getplayer();
    m_pArrowWork->hide();
    m_pArrowEmWork->hide();
    for (cObjBase **p = objbaseArray.begin(); p != objbaseArray.end() && num < MARK_MAX; p++) {
        cObjBase *base = *p;
        if (!isIdInRange(base->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(base->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            continue;
        }
        cGameObj *obj = (cGameObj *)*p;
        if (obj->getRaderMark() == -1) {
            continue;
        }
        dir = *obj->m_pPos - *m_pPlayer->m_pPos;
        dir.y = 0.0f;
        if (fabsf(dir.x) > m_Range || fabsf(dir.z) > m_Range) {
            if (obj->getRaderMark() != MARK_5 && obj->getRaderMark() != MARK_6 && obj->getRaderMark() != MARK_EM && obj->getRaderMark() != MARK_FLASH) {
                continue;
            }
        }
        if (dir.magnitude() > m_Range) {
            if (obj->getRaderMark() != MARK_5 && obj->getRaderMark() != MARK_6 && obj->getRaderMark() != MARK_EM && obj->getRaderMark() != MARK_FLASH) {
                continue;
            }
        }
        ang = m_pPlayer->m_Rot * -1.0f;
        memset(mtx, 0, sizeof(mtx));
        mtx[0][0] = 1.0f;
        mtx[1][1] = 1.0f;
        mtx[2][2] = 1.0f;
        mtx[3][3] = 1.0f;
        sceVu0RotMatrix(mtx, mtx, ang);
        sceVu0ApplyMatrix(dir, mtx, dir);
        diff = dir - cVec(0.0f, 0.0f, 6.0f);
        if (diff.magnitude() > m_Range - 3.0f) {
            if (obj->getRaderMark() != MARK_5 && obj->getRaderMark() != MARK_6 && obj->getRaderMark() != MARK_EM && obj->getRaderMark() != MARK_FLASH) {
                continue;
            }
            if (obj->getRaderMark() == MARK_FLASH || obj->getRaderMark() == MARK_EM) {
                m_pArrowEmWork->offFlag(cIDWork::HIDE);
                m_Mark[num].type = MARK_ARROW_EM;
            } else {
                m_pArrowWork->offFlag(cIDWork::HIDE);
                m_Mark[num].type = MARK_ARROW;
            }
            sceVu0Normalize(dir, dir);
            f32 angle = capVu0Acos(sceVu0InnerProduct(dir, cVec(0.0f, 0.0f, 1.0f)));
            if (dir.x > 0.0f) {
                angle = -angle;
            }
            m_Mark[num].x = angle;
            num++;
            continue;
        }
        dir = dir / (m_Range - 3.0f) * 38.0f;
        m_Mark[num].x = -dir.x + 455.0f;
        m_Mark[num].y = -dir.z + 65.0f;
        f32 height = fabsf(obj->m_pPos->y - m_pPlayer->m_pPos->y);
        if (height > 0.5f && height < 3.0f) {
            f32 rate = (height - 0.5f) / 2.5f;
            m_Mark[num].color = ((u8)((1.0f - rate) * 122.0f) + 5) << 24 | 0x808080;
        } else if (height >= 3.0f) {
            m_Mark[num].color = 0x05808080;
        } else {
            m_Mark[num].color = 0x80808080;
        }
        m_Mark[num].type = obj->getRaderMark();
        if (obj->field_0x564 == OBJ_ID_EM6A) {
            m_Mark[num].color = 0x80808080;
        }
        num++;
    }
    m_MarkNum = num;
    m_pWork[1]->hide();
    m_ID.move();
    m_BackID.move();
    m_ArrowID.addAnimCount();
    m_ArrowEmID.addAnimCount();
}

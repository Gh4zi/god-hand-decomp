/* matches as it stands here as soon as include/vu0.h has "+m"(d) in place of "=m"(d) (process/leads/vu0_target.md; the main session decides). The old note: */
/* cOm60::R0_move, 97.27%, 330 of 330 instructions, 9 places with other registers, all in `*m_pPos += m_Speed * rate`:
   m_pPos gets $v1 and &m_Speed $v0, the game has m_pPos in $v0 and &m_Speed in $v1 (kept in $s5 until `m_Speed *= mtx`).
   Excluded: locals or references for m_pPos and m_Speed, getPos(), c = a + b in place of +=, the order of the vectors, 8 minutes of permute.py.
   Next idea: what makes the two choose first is the number of their uses in the block (tools/lreg.py): one more use of m_pPos,
   or the vectors `from` and `to` as the arguments of the call. */
void cOm60::R0_move() {
    field_0x531 = 2;
    f32 rate = g_EmManage.GetSpeedRate();
    if (m_Time > 0.0f && !m_pParent) {
        if (!g_EmManage.CkPlCatched() && g_EmManage.m_SlotWait <= 0) {
            m_Time -= rate;
        }
        cVec old(*m_pPos);
        cVec hit;
        cVec normal;
        cVec from;
        cVec to;
        *m_pPos += m_Speed * rate;
        m_Speed.y -= 0.026f * rate;
        if (m_Speed.x * m_Speed.x + m_Speed.z * m_Speed.z > 0.000025f) {
            m_Rot += m_RotSpeed * rate;
        } else {
            m_Rot *= 1.0f - 0.1f * rate;
        }
        Adjust_theta_vec(m_Rot);
        from = *m_pPos;
        to = *m_pPos;
        from.y = old.y;
        to.y -= 10.5f;
        if (ChkLine(from, to, &hit, &normal, 2, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
            f32 ground = hit.y + 0.2f;
            if (m_pPos->y < ground) {
                m_pPos->y = ground;
                if (absF(m_Speed.y) < 0.104f) {
                    m_Speed.x = 0.0f;
                    m_Speed.z = 0.0f;
                    m_Speed.y = 0.0f;
                } else {
                    m_Speed.x *= 0.4f;
                    m_Speed.z *= 0.4f;
                    m_Speed.y *= -0.5f;
                    m_RotSpeed *= 0.8f;
                    if (!m_IsBounceSe) {
                        m_IsBounceSe = 1;
                        Snd.SeCall(SE_BLK_0, 0x118, *this, 0, 0, 0, 0);
                    }
                }
            }
        }
        from = old;
        to = *m_pPos;
        if (ChkLine(from, to, &hit, &normal, 1, 4, 0, 0, 0, 0, 0, 0, true) == 1) {
            cMatrix mtx;
            calcReflectMtx(mtx, normal);
            m_Speed *= mtx;
            m_RotSpeed *= 0.8f;
        }
        g_EmManage.func_00292F70(*m_pPos);
        g_EmManage.SetDangerPos(*m_pPos, 2);
    }
    if (m_Time <= 0.0f) {
        Snd.SeStop(m_SeId);
        m_SeId = SND_ID_0;
        Snd.SeCall(SE_BLK_0, 2, *this, 0, 0, 0, 0);
        SetEffectPos(eEffDataType_58, eEffId_6, 0, *m_pPos, 1.0f, -1);
        setDamage();
        KillEffect(this, EFFECT_FUSE, eEspEraseMode_2);
        m_Rno0 = R0_DIE;
    }
}

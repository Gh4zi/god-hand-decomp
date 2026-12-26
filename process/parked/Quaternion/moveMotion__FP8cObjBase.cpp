/* 82%, 345 of 351. The game divides into the register of the 0 (nop nop div.s: the quotient is a local of an inline function) and keeps no copy of the address of field_0x320. Next: the quotient in an inline function, the time in the same variable as the stored member. */
int moveMotion(cObjBase *obj) {
    if (!obj->field_0x428) {
        return 0;
    }
    if (memcmp(obj->field_0x428, "mtb3", 4) != 0) {
        return 1;
    }
    Motion_seq_ctr(obj, obj->field_0x42c);
    f32 rate = Sys.m_SpeedRate;
    if (Sys.m_FrameRate == 1) {
        rate *= 0.5f;
    }
    f32 step = obj->field_0x444 * obj->field_0x440 * rate;
    if (obj->field_0x434 & 0x10) {
        if (obj->field_0x438 > 0.0f) {
            cParts *parts = obj->getParts(0);
            if (parts) {
                VecSub(*parts->m_pLocalPos, *parts->m_pLocalPos, obj->field_0x310);
            }
            obj->field_0x310.set(0.0f, 0.0f, 0.0f);
        }
    }
    f32 blend = 0.0f;
    f32 time = obj->field_0x438 - step;
    if (time < 0.0f) {
        time = 0.0f;
    }
    obj->field_0x438 = time;
    if (time > 0.0f) {
        blend = time / obj->field_0x43c;
    }
    calcMotion(obj);
    obj->m_BlendRate = blend;
    if (obj->field_0x434 & 0x10) {
        cParts *parts = obj->getParts(0);
        if (parts) {
            VecAdd(*parts->m_pLocalPos, *parts->m_pLocalPos, obj->field_0x310);
        }
        obj->field_0x310.set(0.0f, 0.0f, 0.0f);
    }
    cVec rot(*(cVec *)&obj->field_0x340);
    rot.y = -rot.y;
    obj->field_0x330 = obj->field_0x310 - obj->field_0x320;
    obj->field_0x320 = obj->field_0x310;
    VecRotVec(obj->field_0x330, obj->field_0x330, rot, 0);
    obj->field_0x360 = (const f32 *)(obj->field_0x340 - obj->field_0x350);
    Adjust_theta_vec(obj->field_0x360);
    obj->field_0x350 = obj->field_0x340;
    obj->field_0x390 = obj->field_0x370 - obj->field_0x380;
    obj->field_0x380 = obj->field_0x370;
    if (!(obj->field_0x434 & 1)) {
        obj->field_0x430 += step;
        if (step == 1.0f) {
            obj->field_0x430 = (int)(obj->field_0x430 + 0.0001f);
        }
    }
    MOTION_DATA *motion = (MOTION_DATA *)obj->field_0x428;
    if (obj->field_0x434 & 4) {
        if (!(!(obj->field_0x434 & 1) ? obj->field_0x430 <= 0.0f : obj->field_0x430 < 0.0f)) {
            return 0;
        }
        if ((motion->m_Flag & 1) && !(obj->field_0x434 & 8)) {
            obj->field_0x430 = (motion->m_FrameNum - 1) - obj->field_0x440 * rate;
            obj->field_0x320.set(0.0f, 0.0f, 0.0f);
            obj->field_0x350.set(0.0f, 0.0f, 0.0f);
        } else {
            obj->field_0x430 = 0.0f;
        }
    } else {
        if (!(!(obj->field_0x434 & 1) ? obj->field_0x430 >= motion->m_FrameNum - 1 : obj->field_0x430 > motion->m_FrameNum - 1)) {
            return 0;
        }
        if ((motion->m_Flag & 1) && !(obj->field_0x434 & 8)) {
            obj->field_0x430 = clamp(obj->field_0x430 - (motion->m_FrameNum - 1), 0.0f, motion->m_FrameNum - 1.0f);
            obj->field_0x320.set(0.0f, 0.0f, 0.0f);
            obj->field_0x350.set(0.0f, 0.0f, 0.0f);
        } else {
            obj->field_0x430 = motion->m_FrameNum - 1.0f;
        }
    }
    if (obj->field_0x436 < 0xFF) {
        obj->field_0x436++;
    }
    return 1;
}

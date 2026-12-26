/* r105 0x10f8 MoveFlag, 93.7%, 222 of 222 instructions: the same function as in r003 (process/parked/r003/, all causes stand there).
   In front of it stand in the file: const char *FlagName[] = {"om030", "om031", "om032", "om033", "om034", "om035"};
   const int FLAG_NUM = sizeof(FlagName) / sizeof(FlagName[0]); both in the namespace without a name. */
namespace {
inline f32 getWind(f32 time, f32 width) {
    f32 wind;
    if (time < width) {
        wind = time;
    } else {
        wind = width * 2.0f - time;
    }
    return wind;
}

inline f32 getDelay(const int &no) { return no * 0.5f; }

inline void addWind(cOl1c *flag, const cVec &pos, f32 range, const cVec &dir, f32 power) {
    flag->m_Cloth.AddWind(pos, range, dir, power);
}

void MoveFlag() {
    for (int i = 0; i < FLAG_NUM; i++) {
        cOl1c *flag = (cOl1c *)objbaseArray.SearchOM(FlagName[i]);
        if (flag) {
            cVec move;
            cVec dir;
            VecRotVec(move, cVec(frand(-0.5f, 0.5f), frand(0.0f, 1.0f), 0.2f) * 1.0f, flag->m_Rot, 0);
            dir = cVec(0.0f, 0.0f, -1.0f);
            if (Rnd() < 8) {
                cVec pos = *flag->m_pPos + move;
                f32 power = frand(0.05f, 0.15f);
                addWind(flag, pos, 0.7f, dir, power);
            }
            f32 time = Room()->m_WindTime - i * 0.5f;
            f32 wind = getWind(time, Room()->m_WindWidth);
            if (wind < 0.0f) {
                wind = 0.0f;
            }
            f32 power = wind < Room()->m_WindWidth ? wind : Room()->m_WindWidth;
            addWind(flag, *flag->m_pPos, 3.0f, dir, power);
            f32 delay = getDelay(FLAG_NUM);
            Room()->m_WindTime += Room()->m_WindSpeed;
            if (Room()->m_WindWidth * 2.0f + delay < Room()->m_WindTime) {
                Room()->m_WindTime = 0.0f;
                Room()->m_WindWidth = frand(0.2f, 0.5f);
                Room()->m_WindSpeed = frand(0.0001f, 0.05f);
            }
        }
    }
}
}

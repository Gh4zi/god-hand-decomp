/* r505 0x898 cR505::ElectricTask, 433 of 431 instructions, 90.3%.
   Stuck: the loop over the three sparks. The game moves the 1 and the 2 of its tests out of the loop into $fp and $s7 and leaves the upper halves of
   Spark and ids in the loop (moved out too, but without a register: written again in place). Ours moves the two addresses and keeps the numbers inside.
   tools/loops.py: our loop has 64 instructions in the first run, T is 64 there: with 58 or less the 1 would go out too, before the outer loop takes all its 1
   together. All other differences (lui registers, sb of m_IsLive) follow from that.
   int *no = room->m_SparkNo in front of the loop: 62 instructions and 431 of 431 (89.1%, $fp has Spark, $s7 the 2).
   Excluded: cmd as a local, a switch, one tail for all three, continue, references or pointers for the two counters, u32 i.
   The fraction is fpuFraction(), see process/leads/asm_conv_review.md: with it these instructions are equal. */
inline f32 fpuFraction(f32 x) {
    f32 r;
    __asm__ __volatile__(
        "cvt.w.s $f0, %1\n"
        "cvt.s.w $f0, $f0\n"
        "sub.s %0, %1, $f0"
        : "=f"(r)
        : "f"(x)
        : "$f0", "memory");
    return r;
}

/* the floor blinks faster and faster until it is live for a second */
void cR505::ElectricTask(cR505 *room) {
    while (1) {
        if (room->m_IsEnd == true && !room->m_IsLive) {
            room->setFloorAlpha(0.0f);
            break;
        }
        room->m_Time += g_EmManage.GetSpeedRate() * Sys.m_SpeedRate * (1.0f / 30.0f);
        if (room->m_Time < 5.0f) {
            room->m_BlinkTime = 0.0f;
            room->m_BeepTime = 0.0f;
        } else if (room->m_Time < 9.0f) {
            room->m_BeepTime = room->m_BlinkTime = 30.0f;
        } else if (room->m_Time < 11.0f) {
            room->m_BlinkTime = 8.0f;
            room->m_BeepTime = 16.0f;
        } else if (room->m_Time < 12.0f) {
            room->m_BlinkTime = 5.0f;
            room->m_BeepTime = -1.0f;
        } else if (room->m_Time < 13.0f) {
            room->m_BlinkTime = 2.5f;
            room->m_BeepTime = 0.0f;
            if (!room->m_IsLive) {
                room->m_IsLive = true;
                room->m_SparkNo[0] = 0;
                room->m_SparkNo[1] = 0;
                room->m_SparkNo[2] = 0;
                room->m_SparkTimer[0] = 0;
                room->m_SparkTimer[1] = 2;
                room->m_SparkTimer[2] = 4;
                g_SceAt.SetEnable(AT_FLOOR0);
                g_SceAt.SetEnable(AT_FLOOR1);
                g_SceAt.SetEnable(AT_FLOOR2);
                if (g_SceAt.isHit(AT_ROOM, SCE_HIT_0) || room->m_IsDemo) {
                    Snd.SeCall(SE_BLK_2, 210, -1, -1, 0, 0);
                    Snd.SeCall(SE_BLK_2, 211, -1, -1, 0, 0);
                }
            }
        } else {
            room->m_Time = 0.0f;
            room->m_BeepTime = 0.0f;
            if (room->m_IsLive == true) {
                room->m_IsLive = false;
                g_SceAt.SetDisable(AT_FLOOR0);
                g_SceAt.SetDisable(AT_FLOOR1);
                g_SceAt.SetDisable(AT_FLOOR2);
                KillEffect(eEffDataType_1, eEffId_1, eEspEraseMode_2);
                KillEffect(eEffDataType_1, eEffId_2, eEspEraseMode_2);
                KillEffect(eEffDataType_1, eEffId_3, eEspEraseMode_2);
            }
        }
        if (room->m_IsLive == true) {
            /* pairs: SPARK_..., frames */
            static const u8 Spark[] = {
                SPARK_ON, 4, SPARK_OFF, 2, SPARK_ON, 2, SPARK_OFF, 8, SPARK_ON, 16, SPARK_OFF, 8, SPARK_ON, 16, SPARK_WAIT, 60
            };
            int *no = room->m_SparkNo;
            int *timer = room->m_SparkTimer;
            for (int i = 0; i < SPARK_NUM; i++) {
                if (timer[i] > 0) {
                    timer[i]--;
                } else {
                    eEffId ids[SPARK_NUM] = {eEffId_1, eEffId_2, eEffId_3};
                    if (Spark[room->m_SparkNo[i]] == SPARK_ON) {
                        SetEffect(eEffDataType_1, ids[i], 0, 0, -1, (cObj *)-1);
                        timer[i] = Spark[room->m_SparkNo[i] + 1];
                        room->m_SparkNo[i] += 2;
                    } else if (Spark[room->m_SparkNo[i]] == SPARK_OFF) {
                        KillEffect(eEffDataType_1, ids[i], eEspEraseMode_2);
                        timer[i] = Spark[room->m_SparkNo[i] + 1];
                        room->m_SparkNo[i] += 2;
                    } else if (Spark[room->m_SparkNo[i]] == SPARK_WAIT) {
                        timer[i] = Spark[room->m_SparkNo[i] + 1];
                        room->m_SparkNo[i] += 2;
                    }
                }
            }
        }
        room->m_BlinkCount++;
        if (room->m_BlinkTime > 0.0f) {
            f32 rate = room->m_BlinkCount / room->m_BlinkTime;
            rate = fpuFraction(rate);
            f32 alpha = capVu0Sin(rate * (2.0f * PI) - PI) * 0.5f + 0.5f;
            Sce()->debugPrint("alpha:%f", alpha);
            for (int i = 0; i < FLOOR_NUM && room->m_pFloor[i]; i++) {
                room->m_pFloor[i]->m_Color.w = alpha > 0.5f ? 1.0f : alpha;
            }
        } else {
            room->setFloorAlpha(0.0f);
        }
        if (room->m_BeepTime > 0.0f) {
            room->m_BeepTimer -= 1.0f;
            if (room->m_BeepTimer <= 0.0f) {
                if (g_SceAt.isHit(AT_ROOM, SCE_HIT_0) || room->m_IsDemo) {
                    Snd.SeCall(SE_BLK_2, 114, -1, -1, 0, 0);
                }
                room->m_BeepTimer = room->m_BeepTime;
            }
        } else if (room->m_BeepTime == -1.0f) {
            if (g_SceAt.isHit(AT_ROOM, SCE_HIT_0) || room->m_IsDemo) {
                Snd.SeCall(SE_BLK_2, 116, -1, -1, 0, 0);
            }
            room->m_BeepTime = 0.0f;
        } else {
            room->m_BeepTimer = 0.0f;
        }
        Sce()->debugPrint("beep:%1.3f/%1.3f", room->m_BeepTimer, room->m_BeepTime);
        Sce()->sleep(1);
    }
    Sce()->exit();
}


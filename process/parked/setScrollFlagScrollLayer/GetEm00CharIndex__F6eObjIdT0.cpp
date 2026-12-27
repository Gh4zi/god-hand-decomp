/* 86%, 685 of 696 instructions. The table of file and enemy is right (made by running the game's code for each pair). Left: which numbers of the outer switch have a block of their own although they give -1,
   and the order of the cases inside. */
int GetEm00CharIndex(eObjId fileId, eObjId id) {
    int index = -1;
    switch (fileId) {
    case OBJ_ID_EM:
        break;
    case OBJ_ID_EM01:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM01:
            index = 1;
            break;
        case OBJ_ID_EM0C:
            index = 2;
            break;
        case OBJ_ID_EM1A:
            index = 3;
            break;
        case OBJ_ID_EM02:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM02:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM03:
            index = 1;
            break;
        case OBJ_ID_EM0A:
            index = 2;
            break;
        case OBJ_ID_EM0F:
            index = 3;
            break;
        case OBJ_ID_EM02:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM03:
        switch (id) {
        case OBJ_ID_EM50:
            index = 0;
            break;
        case OBJ_ID_EM51:
            index = 1;
            break;
        case OBJ_ID_EM05:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EM04:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM03:
            index = 1;
            break;
        case OBJ_ID_EM0A:
            index = 2;
            break;
        case OBJ_ID_EM14:
            index = 3;
            break;
        case OBJ_ID_EM15:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM05:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM1A:
            index = 1;
            break;
        case OBJ_ID_EM0A:
            index = 2;
            break;
        case OBJ_ID_EM0C:
            index = 3;
            break;
        case OBJ_ID_EM02:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM06:
        switch (id) {
        case OBJ_ID_EM1C:
            index = 0;
            break;
        case OBJ_ID_EM08:
            index = 1;
            break;
        case OBJ_ID_EM0B:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EM07:
        switch (id) {
        case OBJ_ID_EM05:
            index = 0;
            break;
        case OBJ_ID_EM1B:
            index = 1;
            break;
        case OBJ_ID_EM16:
            index = 2;
            break;
        case OBJ_ID_EM42:
            index = 3;
            break;
        }
        break;
    case OBJ_ID_EM08:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM02:
            index = 1;
            break;
        case OBJ_ID_EM05:
            index = 2;
            break;
        case OBJ_ID_EM0F:
            index = 3;
            break;
        case OBJ_ID_EM06:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM09:
        switch (id) {
        case OBJ_ID_EM09:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EM0A:
        switch (id) {
        case OBJ_ID_EM40:
            index = 0;
            break;
        case OBJ_ID_EM07:
            index = 1;
            break;
        case OBJ_ID_EM48:
            index = 2;
            break;
        case OBJ_ID_EM1D:
            index = 3;
            break;
        case OBJ_ID_EM49:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM0B:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM05:
            index = 1;
            break;
        case OBJ_ID_EM45:
            index = 2;
            break;
        case OBJ_ID_EM1E:
            index = 3;
            break;
        case OBJ_ID_EM04:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM0C:
        switch (id) {
        case OBJ_ID_EM04:
            index = 0;
            break;
        case OBJ_ID_EM05:
            index = 1;
            break;
        case OBJ_ID_EM0C:
            index = 2;
            break;
        case OBJ_ID_EM1A:
            index = 3;
            break;
        case OBJ_ID_EM01:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM0D:
        switch (id) {
        case OBJ_ID_EM01:
            index = 0;
            break;
        case OBJ_ID_EM06:
            index = 1;
            break;
        case OBJ_ID_EM10:
            index = 2;
            break;
        case OBJ_ID_EM25:
            index = 3;
            break;
        case OBJ_ID_EM1A:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM0E:
        switch (id) {
        case OBJ_ID_EM45:
            index = 0;
            break;
        case OBJ_ID_EM16:
            index = 1;
            break;
        case OBJ_ID_EM0A:
            index = 2;
            break;
        case OBJ_ID_EM1B:
            index = 3;
            break;
        case OBJ_ID_EM03:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM0F:
        switch (id) {
        case OBJ_ID_EM1A:
            index = 0;
            break;
        case OBJ_ID_EM49:
            index = 1;
            break;
        case OBJ_ID_EM46:
            index = 2;
            break;
        case OBJ_ID_EM07:
            index = 3;
            break;
        case OBJ_ID_EM41:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM10:
        switch (id) {
        case OBJ_ID_EM1A:
            index = 0;
            break;
        case OBJ_ID_EM48:
            index = 1;
            break;
        case OBJ_ID_EM1D:
            index = 2;
            break;
        case OBJ_ID_EM49:
            index = 3;
            break;
        }
        break;
    case OBJ_ID_EM11:
        switch (id) {
        case OBJ_ID_EM11:
            index = 0;
            break;
        case OBJ_ID_EM:
            index = 1;
            break;
        case OBJ_ID_EM03:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EM13:
        switch (id) {
        default:
            index = 0;
            break;
        case OBJ_ID_EM0E:
            index = 1;
            break;
        case OBJ_ID_EM13:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EM14:
        switch (id) {
        case OBJ_ID_EM0A:
            index = 0;
            break;
        case OBJ_ID_EM0C:
            index = 1;
            break;
        case OBJ_ID_EM0D:
            index = 2;
            break;
        case OBJ_ID_EM47:
            index = 3;
            break;
        }
        break;
    case OBJ_ID_EM15:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM02:
            index = 1;
            break;
        case OBJ_ID_EM05:
            index = 2;
            break;
        case OBJ_ID_EM1A:
            index = 3;
            break;
        case OBJ_ID_EM06:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM16:
        switch (id) {
        case OBJ_ID_EM1D:
            index = 0;
            break;
        case OBJ_ID_EM0D:
            index = 1;
            break;
        case OBJ_ID_EM49:
            index = 2;
            break;
        case OBJ_ID_EM07:
            index = 3;
            break;
        case OBJ_ID_EM1A:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM17:
        switch (id) {
        default:
            index = 0;
            break;
        case OBJ_ID_EM0E:
            index = 1;
            break;
        case OBJ_ID_EM02:
            index = 2;
            break;
        case OBJ_ID_EM03:
            index = 3;
            break;
        case OBJ_ID_EM16:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM18:
        switch (id) {
        default:
            index = 0;
            break;
        case OBJ_ID_EM3A:
            index = 1;
            break;
        case OBJ_ID_EM44:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EM1A:
        switch (id) {
        case OBJ_ID_EM42:
            index = 0;
            break;
        case OBJ_ID_EM05:
            index = 1;
            break;
        case OBJ_ID_EM46:
            index = 2;
            break;
        case OBJ_ID_EM1B:
            index = 3;
            break;
        case OBJ_ID_EM16:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM1B:
        switch (id) {
        case OBJ_ID_EM01:
            index = 0;
            break;
        case OBJ_ID_EM45:
            index = 1;
            break;
        case OBJ_ID_EM1B:
            index = 2;
            break;
        case OBJ_ID_EM16:
            index = 3;
            break;
        }
        break;
    case OBJ_ID_EM1C:
        switch (id) {
        case OBJ_ID_EM01:
            index = 0;
            break;
        case OBJ_ID_EM02:
            index = 1;
            break;
        case OBJ_ID_EM03:
            index = 2;
            break;
        case OBJ_ID_EM48:
            index = 3;
            break;
        case OBJ_ID_EM16:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM1D:
        switch (id) {
        case OBJ_ID_EM03:
            index = 0;
            break;
        case OBJ_ID_EM25:
            index = 1;
            break;
        case OBJ_ID_EM26:
            index = 2;
            break;
        case OBJ_ID_EM24:
            index = 3;
            break;
        case OBJ_ID_EM16:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM1E:
        switch (id) {
        case OBJ_ID_EM4F:
            index = 0;
            break;
        case OBJ_ID_EM25:
            index = 1;
            break;
        case OBJ_ID_EM01:
            index = 2;
            break;
        case OBJ_ID_EM24:
            index = 3;
            break;
        case OBJ_ID_EM0D:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM1F:
        switch (id) {
        case OBJ_ID_EM1F:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EM20:
        switch (id) {
        case OBJ_ID_EM20:
            index = 0;
            break;
        case OBJ_ID_EM21:
            index = 1;
            break;
        case OBJ_ID_EM22:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EM23:
        switch (id) {
        case OBJ_ID_EM23:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EM24:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM10:
            index = 1;
            break;
        case OBJ_ID_EM45:
            index = 2;
            break;
        case OBJ_ID_EM1E:
            index = 3;
            break;
        case OBJ_ID_EM04:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM25:
        switch (id) {
        case OBJ_ID_EM01:
            index = 0;
            break;
        case OBJ_ID_EM06:
            index = 1;
            break;
        case OBJ_ID_EM04:
            index = 2;
            break;
        case OBJ_ID_EM25:
            index = 3;
            break;
        case OBJ_ID_EM1A:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM3A:
        switch (id) {
        default:
            index = 0;
            break;
        case OBJ_ID_EM42:
            index = 1;
            break;
        case OBJ_ID_EM25:
            index = 2;
            break;
        case OBJ_ID_EM04:
            index = 3;
            break;
        case OBJ_ID_EM47:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM40:
        switch (id) {
        case OBJ_ID_EM40:
            index = 0;
            break;
        case OBJ_ID_EM49:
            index = 1;
            break;
        case OBJ_ID_EM1E:
            index = 2;
            break;
        case OBJ_ID_EM45:
            index = 3;
            break;
        }
        break;
    case OBJ_ID_EM41:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM01:
            index = 1;
            break;
        case OBJ_ID_EM04:
            index = 2;
            break;
        case OBJ_ID_EM25:
            index = 3;
            break;
        case OBJ_ID_EM47:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM42:
        switch (id) {
        case OBJ_ID_EM01:
            index = 0;
            break;
        case OBJ_ID_EM06:
            index = 1;
            break;
        case OBJ_ID_EM42:
            index = 2;
            break;
        case OBJ_ID_EM25:
            index = 3;
            break;
        case OBJ_ID_EM1A:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM43:
        switch (id) {
        case OBJ_ID_EM47:
            index = 0;
            break;
        case OBJ_ID_EM05:
            index = 1;
            break;
        case OBJ_ID_EM42:
            index = 2;
            break;
        case OBJ_ID_EM1A:
            index = 3;
            break;
        case OBJ_ID_EM0C:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM44:
        switch (id) {
        case OBJ_ID_EM44:
            index = 0;
            break;
        case OBJ_ID_EM3A:
            index = 1;
            break;
        case OBJ_ID_EM1A:
            index = 2;
            break;
        case OBJ_ID_EM1C:
            index = 3;
            break;
        case OBJ_ID_EM4F:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM46:
        switch (id) {
        case OBJ_ID_EM16:
            index = 0;
            break;
        case OBJ_ID_EM05:
            index = 1;
            break;
        case OBJ_ID_EM46:
            index = 2;
            break;
        case OBJ_ID_EM1B:
            index = 3;
            break;
        }
        break;
    case OBJ_ID_EM47:
        switch (id) {
        case OBJ_ID_EM47:
            index = 0;
            break;
        case OBJ_ID_EM4F:
            index = 1;
            break;
        }
        break;
    case OBJ_ID_EM4F:
        switch (id) {
        case OBJ_ID_EM0C:
            index = 0;
            break;
        case OBJ_ID_EM4F:
            index = 1;
            break;
        case OBJ_ID_EM40:
            index = 2;
            break;
        case OBJ_ID_EM46:
            index = 3;
            break;
        case OBJ_ID_EM49:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM52:
        switch (id) {
        case OBJ_ID_EM52:
            index = 0;
            break;
        case OBJ_ID_EM04:
            index = 1;
            break;
        case OBJ_ID_EM1E:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EM56:
        switch (id) {
        case OBJ_ID_EM56:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EM58:
        switch (id) {
        case OBJ_ID_EM56:
            index = 0;
            break;
        case OBJ_ID_EM:
            index = 1;
            break;
        }
        break;
    case OBJ_ID_EM5A:
        switch (id) {
        case OBJ_ID_EM5A:
            index = 0;
            break;
        case OBJ_ID_EM5B:
            index = 1;
            break;
        }
        break;
    case OBJ_ID_EM60:
        switch (id) {
        case OBJ_ID_EM60:
            index = 0;
            break;
        case OBJ_ID_EM50:
            index = 1;
            break;
        }
        break;
    case OBJ_ID_EM64:
        switch (id) {
        case OBJ_ID_EM64:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EM65:
        switch (id) {
        case OBJ_ID_EM65:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EM6A:
        switch (id) {
        case OBJ_ID_EM6A:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EM70:
        switch (id) {
        case OBJ_ID_EM70:
            index = 0;
            break;
        case OBJ_ID_EM74:
            index = 1;
            break;
        case OBJ_ID_EM0C:
            index = 2;
            break;
        case OBJ_ID_EM02:
            index = 3;
            break;
        case OBJ_ID_EM10:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM75:
        switch (id) {
        case OBJ_ID_EM75:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EM76:
        switch (id) {
        case OBJ_ID_EM76:
            index = 0;
            break;
        case OBJ_ID_EM24:
            index = 1;
            break;
        case OBJ_ID_EM26:
            index = 2;
            break;
        case OBJ_ID_EM0F:
            index = 3;
            break;
        case OBJ_ID_EM0D:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM78:
        switch (id) {
        case OBJ_ID_EM78:
            index = 0;
            break;
        case OBJ_ID_EM0F:
            index = 1;
            break;
        }
        break;
    case OBJ_ID_EM79:
        switch (id) {
        case OBJ_ID_EM79:
            index = 0;
            break;
        case OBJ_ID_EM0F:
            index = 1;
            break;
        }
        break;
    case OBJ_ID_EM7E:
        switch (id) {
        case OBJ_ID_EM7E:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EMA2:
        switch (id) {
        case OBJ_ID_EMA2:
            index = 0;
            break;
        case OBJ_ID_EMA3:
            index = 1;
            break;
        case OBJ_ID_EMA4:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EMA3:
        switch (id) {
        case OBJ_ID_EMA7:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EMA4:
        switch (id) {
        case OBJ_ID_EMA2:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EMA5:
        switch (id) {
        case OBJ_ID_EMA2:
            index = 0;
            break;
        case OBJ_ID_EMA3:
            index = 1;
            break;
        case OBJ_ID_EMA4:
            index = 2;
            break;
        case OBJ_ID_EMA5:
            index = 3;
            break;
        case OBJ_ID_EMA6:
            index = 4;
            break;
        case OBJ_ID_EMA7:
            index = 5;
            break;
        case OBJ_ID_EMA9:
            index = 6;
            break;
        case OBJ_ID_EMAB:
            index = 7;
            break;
        }
        break;
    case OBJ_ID_EMA7:
        switch (id) {
        case OBJ_ID_EMA2:
            index = 0;
            break;
        case OBJ_ID_EMA3:
            index = 1;
            break;
        case OBJ_ID_EMA5:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EMA8:
        switch (id) {
        case OBJ_ID_EMA2:
            index = 0;
            break;
        case OBJ_ID_EMA3:
            index = 1;
            break;
        case OBJ_ID_EMA6:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EM3B:
        switch (id) {
        default:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EMA9:
        switch (id) {
        case OBJ_ID_EMA9:
            index = 0;
            break;
        }
        break;
    }
    return index;
}

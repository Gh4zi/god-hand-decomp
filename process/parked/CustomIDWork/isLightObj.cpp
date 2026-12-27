/* isLightObj__Fi
   61.9%. Each range is "slti min; xori 1; beqz; v = 0; slti max + 1": the first test is kept as a value, the limits are constants (0x1FF, 0x300, 0x500, 0x600). isInRange with references and five other inlines give bnez without the xori (52 to 67%). Next: a macro, or an inline with a u8 or bool local for the first test */
/* whether the light areas count for an object of this kind */
bool isLightObj(int id) {
    if (isIdIn(id, OBJ_ID_PL, OBJ_ID_EM - 1) || isIdIn(id, OBJ_ID_EM, OBJ_ID_OM) || isIdIn(id, OBJ_ID_OM, OBJ_ID_EF)) {
        return true;
    }
    if (isIdIn(id, OBJ_ID_EF, OBJ_ID_EL)) {
        return true;
    }
    return id == 0xFF01 || id == 0xFF02;
}

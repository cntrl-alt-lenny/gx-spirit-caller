/* func_ov002_02240e5c: bail if idx is in range and Ov002_IsTrapMonster fails, else
 * forward to 022017dc(arg0, arg1, arg2). */
extern int Ov002_IsTrapMonster(int player, int idx);
extern int Ov002_IsAlternateEffectTarget(void *arg0, int player, int idx);

int func_ov002_02240e5c(void *arg0, int arg1, int arg2) {
    if (arg2 < 5 && Ov002_IsTrapMonster(arg1, arg2) == 0)
        return 0;
    return Ov002_IsAlternateEffectTarget(arg0, arg1, arg2);
}

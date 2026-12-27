/* Ov002_FitsUnchosenSlot: require Ov002_EffectFitsSlot, then report 0223e0c4(arg0, arg1,
 * arg2) clear. */
extern int Ov002_EffectFitsSlot(void *effect, int player, int slot);
extern int Ov002_HasChosenSlot(void *arg0, int arg1, int arg2);

int Ov002_FitsUnchosenSlot(void *arg0, int arg1, int arg2) {
    if (Ov002_EffectFitsSlot(arg0, arg1, arg2) == 0)
        return 0;
    return Ov002_HasChosenSlot(arg0, arg1, arg2) == 0;
}

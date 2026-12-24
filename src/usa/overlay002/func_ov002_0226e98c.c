/* func_ov002_0226e98c: when Ov002_CountFreeMonsterZones(arg0) and 021c37e4(arg0,arg1) >= 5,
 * report Ov002_CountSpellTrapsBelowCounterLimit(arg0, 0x1AA3) positive. */
extern int Ov002_CountFreeMonsterZones(int player);
extern int func_ov002_021c37e4(int player, int arg1);
extern int Ov002_CountSpellTrapsBelowCounterLimit(int player, int code);

int func_ov002_0226e98c(int arg0, int arg1) {
    if (Ov002_CountFreeMonsterZones(arg0) != 0 && func_ov002_021c37e4(arg0, arg1) >= 5)
        return Ov002_CountSpellTrapsBelowCounterLimit(arg0, 0x1AA3) > 0;
    return 0;
}

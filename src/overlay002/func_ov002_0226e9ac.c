/* func_ov002_0226e9ac: accept when Ov002_CountFreeMonsterZones(arg0), 021c38c4(arg0,arg1) >= 5,
 * and Ov002_CountUnusedInGraveWithoutPlayerEffect(arg0, 0x197F) all hold. */
extern int Ov002_CountFreeMonsterZones(int player);
extern int func_ov002_021c38c4(int player, int arg1);
extern int Ov002_CountUnusedInGraveWithoutPlayerEffect(int player, int code);

int func_ov002_0226e9ac(int arg0, int arg1) {
    if (Ov002_CountFreeMonsterZones(arg0) != 0 && func_ov002_021c38c4(arg0, arg1) >= 5
        && Ov002_CountUnusedInGraveWithoutPlayerEffect(arg0, 0x197F) != 0)
        return 1;
    return 0;
}

/* func_ov002_0226e9e0: guard on Ov002_FindFreeMonsterZone(player,arg1)>=0 (true
 * -> 1). Else scan i in [0,4]: pick Ov002_CanTributeForSummon or _bc7e8 by
 * arg1's sign (both called as (player,player,i)); if nonzero, confirm via
 * Ov002_IsZoneUsable(player,i). */
extern int Ov002_FindFreeMonsterZone(int player);
extern int Ov002_CanTribute(int player, int player2, int i);
extern int Ov002_CanTributeForSummon(int player, int player2, int i);
extern int Ov002_IsZoneUsable(int player, int i);

int func_ov002_0226e9e0(int player, int arg1) {
    int i;

    if (Ov002_FindFreeMonsterZone(player) >= 0)
        return 1;

    for (i = 0; i <= 4; i++) {
        int result;
        if (arg1 > 0)
            result = Ov002_CanTribute(player, player, i);
        else
            result = Ov002_CanTributeForSummon(player, player, i);

        if (result != 0) {
            if (Ov002_IsZoneUsable(player, i) != 0)
                return 1;
        }
    }
    return 0;
}

/* Ov002_CountFreeMonsterZones: count how many of 5 slots pass a predicate, then
 * clamp the count against a capacity when a global gate is set.
 * Hub: 28 band-callers.
 *
 *   - count = number of i in [0,5) with Ov002_IsZoneFreeIncludingBattle(arg0, i) != 0
 *   - if Ov002_CountActiveCards(0x16df) != 0:
 *         if (count >= 5 - Ov002_CountFieldCardsIncludingBattle(arg0))
 *             count = 5 - Ov002_CountFieldCardsIncludingBattle(arg0);   // re-evaluated (2 calls)
 *         if (count <= 0) count = 0;
 *   - return count;
 */

extern int Ov002_IsZoneFreeIncludingBattle(int player, int slot);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountFieldCardsIncludingBattle(int player);

int Ov002_CountFreeMonsterZones(int arg0) {
    int i;
    int count = 0;
    for (i = 0; i < 5; i++) {
        if (Ov002_IsZoneFreeIncludingBattle(arg0, i) != 0)
            count++;
    }
    if (Ov002_CountActiveCards(0x16df) != 0) {
        if (count >= 5 - Ov002_CountFieldCardsIncludingBattle(arg0))
            count = 5 - Ov002_CountFieldCardsIncludingBattle(arg0);
        if (count <= 0)
            count = 0;
    }
    return count;
}

/* Ov002_CountFreeSpellZones: count how many of Ov002_IsZoneEmptyAndUsable(arg0,i) for i in [5,10)
 * are nonzero; if Ov002_CountActiveCards(0x16df) is set, possibly recompute the count
 * via Ov002_CountFieldCardsIncludingBattle(arg0), then clamp to >=0. */
extern int Ov002_IsZoneEmptyAndUsable(int arg0, int arg1);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountFieldCardsIncludingBattle(int player);

int Ov002_CountFreeSpellZones(int arg0) {
    int i;
    int result = 0;
    for (i = 5; i < 10; i++) {
        if (Ov002_IsZoneEmptyAndUsable(arg0, i) != 0)
            result++;
    }
    if (Ov002_CountActiveCards(0x16df) != 0) {
        if (result >= 5 - Ov002_CountFieldCardsIncludingBattle(arg0)) {
            result = 5 - Ov002_CountFieldCardsIncludingBattle(arg0);
        }
        if (result <= 0)
            result = 0;
    }
    return result;
}

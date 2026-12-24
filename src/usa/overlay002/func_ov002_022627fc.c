/* func_ov002_022627fc: chain of independent gate checks on player `a`,
 * then (if the Ov002_CountInHand fast-path fails) a fallback check on
 * the OTHER player (1 - a) via Ov002_CountActiveCardsOf.
 */
extern int Ov002_SlotHasEffect(int a, int b, int c);
extern int Ov002_CountMonsters(int a);
extern int Ov002_CountSpellsAndTraps(int a);
extern int Ov002_CountInHand(int a, int b);
extern int Ov002_CountActiveCardsOf(int a, int b, int c);
extern char data_ov002_022cf098[];

int func_ov002_022627fc(int a) {
    int other;

    if (Ov002_SlotHasEffect(a, 11, 0x14ff) == 0)
        return 0;
    if (*(int *)(data_ov002_022cf098 + (a & 1) * 0x868) != 0)
        return 0;
    if (Ov002_CountMonsters(a) != 0)
        return 0;
    if (Ov002_CountSpellsAndTraps(a) != 0)
        return 0;

    other = 1 - a;
    if (Ov002_CountInHand(other, 0x14ff) != 0)
        goto success;
    if (Ov002_CountActiveCardsOf(other, 0x14ff, -1) == 0)
        return 0;
success:
    return 1;
}

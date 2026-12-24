/* func_ov002_021b02f0: guard chain — requires Ov002_CountActiveCardsOf(arg0, 0x1468, -1)
 * nonzero, then three Ov002_FindFaceUpSpellOrTrap lookups (0x1497/0x1498/0x1499) each
 * non-negative, final result is Ov002_FindFaceUpSpellOrTrap(arg0, 0x149a) >= 0. */
extern int Ov002_CountActiveCardsOf(int player, int code, int arg);
extern int Ov002_FindFaceUpSpellOrTrap(int a, int b);

int func_ov002_021b02f0(int arg0) {
    if (Ov002_CountActiveCardsOf(arg0, 0x1468, -1) == 0)
        return 0;
    if (Ov002_FindFaceUpSpellOrTrap(arg0, 0x1497) < 0)
        return 0;
    if (Ov002_FindFaceUpSpellOrTrap(arg0, 0x1498) < 0)
        return 0;
    if (Ov002_FindFaceUpSpellOrTrap(arg0, 0x1499) < 0)
        return 0;
    return Ov002_FindFaceUpSpellOrTrap(arg0, 0x149a) >= 0;
}

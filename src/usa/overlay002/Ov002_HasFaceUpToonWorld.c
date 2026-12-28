/* Ov002_HasFaceUpToonWorld: helper-call + signed-bool (return 1 iff ≥ 0). */

extern int Ov002_FindFaceUpSpellOrTrap(int player, int cardId);

int Ov002_HasFaceUpToonWorld(int arg) {
    return Ov002_FindFaceUpSpellOrTrap(arg, 0x12be) >= 0;
}

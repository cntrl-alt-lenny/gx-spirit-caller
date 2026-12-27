enum { THE_EYE_OF_TRUTH = 0x137b };

extern int Ov002_ScanStandbySpellTrapEffects(int player, int cardId);

int Ov002_StandbyTheEyeOfTruth(int turnPlayer) {
    return Ov002_ScanStandbySpellTrapEffects(1 - turnPlayer, THE_EYE_OF_TRUTH);
}

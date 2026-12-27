enum { SNATCH_STEAL = 0x1322 };

extern int Ov002_ScanStandbySpellTrapEffects(int player, int cardId);

int Ov002_StandbySnatchSteal(int turnPlayer) {
    return Ov002_ScanStandbySpellTrapEffects(1 - turnPlayer, SNATCH_STEAL);
}

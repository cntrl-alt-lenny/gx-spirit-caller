enum { MINOR_GOBLIN_OFFICIAL = 0x1355 };

extern int Ov002_ScanStandbySpellTrapEffects(int player, int cardId);

int Ov002_StandbyMinorGoblinOfficial(int turnPlayer) {
    return Ov002_ScanStandbySpellTrapEffects(1 - turnPlayer, MINOR_GOBLIN_OFFICIAL);
}

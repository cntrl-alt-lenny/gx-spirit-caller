enum { BLIND_DESTRUCTION = 0x1494 };

extern int Ov002_ScanStandbySpellTrapEffects(int player, int cardId);

int Ov002_StandbyBlindDestruction(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbySpellTrapEffects(turnPlayer, BLIND_DESTRUCTION);
}

extern int Ov002_ScanBothMonsterEffects(int player, int cardId);

int Ov002_EndPhaseCard6689(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanBothMonsterEffects(turnPlayer, 0x1a21);
}

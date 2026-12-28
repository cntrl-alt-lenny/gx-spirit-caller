extern int Ov002_ScanPlayerMonsterEffects(int player, int cardId);

int Ov002_EndPhaseCard4559(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanPlayerMonsterEffects(turnPlayer, 0x11cf);
}

extern int Ov002_ScanPlayerMonsterEffects(int player, int);

int Ov002_EndPhaseCard5255(int turnPlayer) {
    return Ov002_ScanPlayerMonsterEffects(1 - turnPlayer, 0x1487);
}

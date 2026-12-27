extern int Ov002_ScanPlayerMonsterEffects(int player, int);

int Ov002_EndPhaseCard6858(int turnPlayer) {
    return Ov002_ScanPlayerMonsterEffects(1 - turnPlayer, 0x1aca);
}

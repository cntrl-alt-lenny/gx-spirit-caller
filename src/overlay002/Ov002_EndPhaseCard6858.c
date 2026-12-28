extern int Ov002_ScanPlayerMonsterEffects(int player, int arg1);

int Ov002_EndPhaseCard6858(int turnPlayer) {
    return Ov002_ScanPlayerMonsterEffects(1 - turnPlayer, 0x1aca);
}

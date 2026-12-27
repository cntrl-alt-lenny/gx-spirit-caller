extern int Ov002_ScanStandbyMonsterEffects(int player, int cardId);

int Ov002_StandbyCard6757(int turnPlayer) {
    return Ov002_ScanStandbyMonsterEffects(1 - turnPlayer, 0x1a65);
}

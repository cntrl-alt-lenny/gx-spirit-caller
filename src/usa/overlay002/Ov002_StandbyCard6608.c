extern int Ov002_ScanStandbyMonsterEffects(int player, int cardId);

int Ov002_StandbyCard6608(int turnPlayer) {
    return Ov002_ScanStandbyMonsterEffects(1 - turnPlayer, 0x19d0);
}

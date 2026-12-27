extern int Ov002_ScanStandbyMonsterEffects(int player, int cardId);

int Ov002_StandbyCard5518(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbyMonsterEffects(turnPlayer, 0x158e);
}

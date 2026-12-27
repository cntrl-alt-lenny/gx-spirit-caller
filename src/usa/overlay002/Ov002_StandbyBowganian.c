enum { BOWGANIAN = 0x1637 };

extern int Ov002_ScanStandbyMonsterEffects(int player, int cardId);

int Ov002_StandbyBowganian(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbyMonsterEffects(turnPlayer, BOWGANIAN);
}

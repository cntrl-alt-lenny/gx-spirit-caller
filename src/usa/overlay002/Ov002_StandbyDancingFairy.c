enum { DANCING_FAIRY = 0x1451 };

extern int Ov002_ScanStandbyMonsterEffects(int player, int cardId);

int Ov002_StandbyDancingFairy(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbyMonsterEffects(turnPlayer, DANCING_FAIRY);
}

enum { WHITE_MAGICIAN_PIKERU = 0x1757 };

extern int Ov002_ScanStandbyMonsterEffects(int player, int cardId);

int Ov002_StandbyWhiteMagicianPikeru(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbyMonsterEffects(turnPlayer, WHITE_MAGICIAN_PIKERU);
}

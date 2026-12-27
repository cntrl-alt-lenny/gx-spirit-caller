enum { EBON_MAGICIAN_CURRAN = 0x191d };

extern int Ov002_ScanStandbyMonsterEffects(int player, int cardId);

int Ov002_StandbyEbonMagicianCurran(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbyMonsterEffects(turnPlayer, EBON_MAGICIAN_CURRAN);
}

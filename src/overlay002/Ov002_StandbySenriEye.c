enum { SENRI_EYE = 0x1628 };

extern int Ov002_ScanStandbySpellTrapEffects(int player, int cardId);

int Ov002_StandbySenriEye(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbySpellTrapEffects(turnPlayer, SENRI_EYE);
}

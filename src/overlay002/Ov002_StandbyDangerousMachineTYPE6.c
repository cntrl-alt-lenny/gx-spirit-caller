enum { DANGEROUS_MACHINE_TYPE_6 = 0x1738 };

extern int Ov002_ScanStandbySpellTrapEffects(int player, int cardId);

int Ov002_StandbyDangerousMachineTYPE6(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbySpellTrapEffects(turnPlayer, DANGEROUS_MACHINE_TYPE_6);
}

enum { JAM_BREEDING_MACHINE = 0x13ff };

extern int Ov002_ScanStandbySpellTrapEffects(int player, int cardId);

int Ov002_StandbyJamBreedingMachine(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbySpellTrapEffects(turnPlayer, JAM_BREEDING_MACHINE);
}

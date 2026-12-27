enum { OMINOUS_FORTUNETELLING = 0x1519 };

extern int Ov002_ScanStandbySpellTrapEffects(int player, int cardId);

int Ov002_StandbyOminousFortunetelling(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbySpellTrapEffects(turnPlayer, OMINOUS_FORTUNETELLING);
}

extern int Ov002_ScanStandbySpellTrapEffects(int player, int cardId);

int Ov002_StandbyCard6263(int turnPlayer) {
    return Ov002_ScanStandbySpellTrapEffects(1 - turnPlayer, 0x1877);
}

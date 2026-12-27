extern int Ov002_ScanStandbySpellTrapEffects(int player, int cardId);

int Ov002_StandbyCard4976(int turnPlayer) {
    return Ov002_ScanStandbySpellTrapEffects(1 - turnPlayer, 0x1370);
}

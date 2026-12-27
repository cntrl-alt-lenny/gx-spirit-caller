enum { NEEDLE_WALL = 0x1545 };

extern int Ov002_ScanStandbySpellTrapEffects(int player, int cardId);

int Ov002_StandbyNeedleWall(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbySpellTrapEffects(turnPlayer, NEEDLE_WALL);
}

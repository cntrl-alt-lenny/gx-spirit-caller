enum { DESTINY_HERO_CAPTAIN_TENACIOUS = 0x1a03 };

extern int Ov002_ScanStandbyMonsterEffects(int player, int cardId);

int Ov002_StandbyDestinyHeroCaptainTenacious(
        int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbyMonsterEffects(turnPlayer, DESTINY_HERO_CAPTAIN_TENACIOUS);
}

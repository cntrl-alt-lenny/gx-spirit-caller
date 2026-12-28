enum { LITTLE_WINGUARD = 0x12a3 };

extern int Ov002_ScanPlayerMonsterEffects(int player, int arg1);

int Ov002_EndPhaseLittleWinguard(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanPlayerMonsterEffects(turnPlayer, LITTLE_WINGUARD);
}

enum { BOTTOMLESS_SHIFTING_SAND = 0x1540 };

extern int Ov002_ScanPlayerBackRowEffects(int player, int arg1);

int Ov002_EndPhaseBottomlessShiftingSand(int turnPlayer) {
    return Ov002_ScanPlayerBackRowEffects(1 - turnPlayer, BOTTOMLESS_SHIFTING_SAND);
}

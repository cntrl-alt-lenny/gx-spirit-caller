enum { LABYRINTH_OF_NIGHTMARE = 0x17b6 };

extern int Ov002_ScanBothBackRowEffects(int arg1);

int Ov002_EndPhaseLabyrinthOfNightmare(int unused, int unused1, int unused2, int unused3) {
    return Ov002_ScanBothBackRowEffects(LABYRINTH_OF_NIGHTMARE);
}

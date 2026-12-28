extern int Ov002_ScanBothBackRowEffects(int cardId);

int Ov002_EndPhaseCard6514(int unused, int unused1, int unused2, int unused3) {
    return Ov002_ScanBothBackRowEffects(0x1972);
}

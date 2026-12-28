enum { GREED = 0x1802 };

extern int Ov002_ScanBothBackRowEffects(int cardId);

int Ov002_EndPhaseGreed(int unused, int unused1, int unused2, int unused3) {
    return Ov002_ScanBothBackRowEffects(GREED);
}

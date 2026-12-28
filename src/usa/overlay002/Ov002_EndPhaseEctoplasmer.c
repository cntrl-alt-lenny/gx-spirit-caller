enum { ECTOPLASMER = 0x12dc };

extern int Ov002_ScanBothBackRowEffects(int arg1);

int Ov002_EndPhaseEctoplasmer(int unused, int unused1, int unused2, int unused3) {
    return Ov002_ScanBothBackRowEffects(ECTOPLASMER);
}

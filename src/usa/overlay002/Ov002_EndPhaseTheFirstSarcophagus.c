enum { THE_FIRST_SARCOPHAGUS = 0x17af };

extern int Ov002_ScanPlayerBackRowEffects(int player, int);

int Ov002_EndPhaseTheFirstSarcophagus(int turnPlayer) {
    return Ov002_ScanPlayerBackRowEffects(1 - turnPlayer, THE_FIRST_SARCOPHAGUS);
}

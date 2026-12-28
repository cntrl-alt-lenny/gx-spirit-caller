enum { THE_FIRST_SARCOPHAGUS = 0x17af };

extern int Ov002_ScanPlayerBackRowEffects(int player, int arg1);

int Ov002_EndPhaseTheFirstSarcophagus(int turnPlayer) {
    return Ov002_ScanPlayerBackRowEffects(1 - turnPlayer, THE_FIRST_SARCOPHAGUS);
}

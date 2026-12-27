extern unsigned int Ov002_NextDuelRandom15(void);

unsigned int Ov002_Random(unsigned int upperBound) {
    return (upperBound * Ov002_NextDuelRandom15()) >> 15;
}

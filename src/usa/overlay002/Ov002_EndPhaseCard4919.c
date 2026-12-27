extern int Ov002_DestroyEndPhaseMonsters(unsigned int turnPlayer, int effectId);

int Ov002_EndPhaseCard4919(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_DestroyEndPhaseMonsters(turnPlayer, 0x1337);
}

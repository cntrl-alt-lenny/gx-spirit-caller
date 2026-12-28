extern int Ov002_TriggerEndPhaseNeosFusions(int turnPlayer, int effectValue);

int Ov002_TriggerEndPhaseNeosFusionsWithOne(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_TriggerEndPhaseNeosFusions(turnPlayer, 0x1);
}

extern int Ov002_TriggerEndPhaseGraveEffect(int turnPlayer, int effectId);

int Ov002_EndPhaseCard6815(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_TriggerEndPhaseGraveEffect(turnPlayer, 0x1a9f);
}

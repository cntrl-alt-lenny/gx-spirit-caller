enum { PIKERU_S_SECOND_SIGHT = 0x18d5 };

extern int Ov002_UpdateEndPhaseTurnCounter(int player, int effectId, int duration);

int Ov002_EndPhasePikerusSecondSight(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_UpdateEndPhaseTurnCounter(turnPlayer, PIKERU_S_SECOND_SIGHT, 2);
}

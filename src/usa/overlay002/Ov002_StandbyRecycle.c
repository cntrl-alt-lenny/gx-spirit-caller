enum { RECYCLE = 0x16d5 };

extern int Ov002_OfferStandbyEffect(int player, int cardId);

int Ov002_StandbyRecycle(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_OfferStandbyEffect(turnPlayer, RECYCLE);
}

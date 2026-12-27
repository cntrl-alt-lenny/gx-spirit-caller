enum { INSPECTION = 0x1367 };

extern int Ov002_OfferStandbyEffect(int player, int cardId);

int Ov002_StandbyInspection(int turnPlayer) {
    return Ov002_OfferStandbyEffect(1 - turnPlayer, INSPECTION);
}

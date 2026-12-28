/* Searches the copy records for a known copy of the card. */
extern int Ov002_IsCardIdKnown(int id);

int Ov002_IsDuelBonusCardKnown(int cardId) {
    return Ov002_IsCardIdKnown(cardId);
}

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int Ov002_IsSummonTypeAllowed(int player, int type);
extern int Ov002_IsSummonAttributeValueAllowed(int player, int attribute);

/* May the player summon a monster with the card's Type and Attribute? The check of the Type,
 * Ov002_IsSummonTypeAllowed, always says yes. */
int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId) {
    if (Ov002_IsSummonTypeAllowed(player, Card_GetType(cardId)) == 0) {
        return 0;
    }
    return Ov002_IsSummonAttributeValueAllowed(player, Card_GetAttribute(cardId)) != 0;
}

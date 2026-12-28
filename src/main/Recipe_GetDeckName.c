extern char *Deck_GetName(int index);
extern unsigned short gRecipeDeckNumbers[];

char *Recipe_GetDeckName(int recipe) {
    return Deck_GetName(gRecipeDeckNumbers[recipe]);
}

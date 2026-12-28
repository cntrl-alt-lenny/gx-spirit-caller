extern const char *Deck_GetFile(int index);
extern unsigned short gRecipeDeckNumbers[];

const char *Recipe_GetDeckFile(int recipe) {
    return Deck_GetFile(gRecipeDeckNumbers[recipe]);
}

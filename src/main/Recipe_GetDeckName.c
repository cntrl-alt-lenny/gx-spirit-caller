extern char *Deck_GetName(int index);
extern unsigned short data_020b4a2c[];

char *Recipe_GetDeckName(int recipe) {
    return Deck_GetName(data_020b4a2c[recipe]);
}

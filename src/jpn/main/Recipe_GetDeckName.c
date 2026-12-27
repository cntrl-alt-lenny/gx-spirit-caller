extern char *Deck_GetName(int index);
extern unsigned short data_020b4938[];

char *Recipe_GetDeckName(int recipe) {
    return Deck_GetName(data_020b4938[recipe]);
}

extern const char *Deck_GetFile(int index);
extern unsigned short data_020b4a2c[];

const char *Recipe_GetDeckFile(int recipe) {
    return Deck_GetFile(data_020b4a2c[recipe]);
}

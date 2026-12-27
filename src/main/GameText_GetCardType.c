extern char data_020c6a9c[];
extern char *GameText_Get(int id);

char *GameText_GetCardType(int id) {
    if (id == 0) {
        return data_020c6a9c;
    }
    return GameText_Get(id + 0x1f4);
}

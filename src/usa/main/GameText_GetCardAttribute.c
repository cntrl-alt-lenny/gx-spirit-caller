extern char data_020c69bc[];
extern char *GameText_Get(int id);

char *GameText_GetCardAttribute(int id) {
    if (id == 0) {
        return data_020c69bc;
    }
    return GameText_Get(id + 0x212);
}

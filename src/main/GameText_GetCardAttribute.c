extern char gEmptyText[];
extern char *GameText_Get(int id);

char *GameText_GetCardAttribute(int id) {
    if (id == 0) {
        return gEmptyText;
    }
    return GameText_Get(id + 0x212);
}

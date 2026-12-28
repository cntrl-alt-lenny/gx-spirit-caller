extern char gEmptyText[];
extern char *DialogText_Get(int index);

char *Card_GetKindName(int kind) {
    if (kind == 0) {
        return gEmptyText;
    }
    return DialogText_Get(kind + 550);
}

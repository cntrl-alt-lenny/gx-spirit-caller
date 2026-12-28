extern char gEmptyText[];
extern char *DialogText_Get(int index);

char *Card_GetTypeName(int type) {
    if (type == 0) {
        return gEmptyText;
    }
    return DialogText_Get(type + 500);
}

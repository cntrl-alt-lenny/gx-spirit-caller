extern char data_020c6a9c[];
extern char *DialogText_Get(int index);

char *Card_GetTypeName(int type) {
    if (type == 0) {
        return data_020c6a9c;
    }
    return DialogText_Get(type + 500);
}

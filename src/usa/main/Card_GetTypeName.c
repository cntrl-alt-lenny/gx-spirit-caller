extern char data_020c69bc[];
extern char *DialogText_Get(int index);

char *Card_GetTypeName(int type) {
    if (type == 0) {
        return data_020c69bc;
    }
    return DialogText_Get(type + 500);
}

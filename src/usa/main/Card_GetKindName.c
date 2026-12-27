extern char data_020c69bc[];
extern char *DialogText_Get(int index);

char *Card_GetKindName(int kind) {
    if (kind == 0) {
        return data_020c69bc;
    }
    return DialogText_Get(kind + 550);
}

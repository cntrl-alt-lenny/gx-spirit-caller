extern char data_020c69bc[];
extern char *DialogText_Get(int index);

char *Card_GetAttributeName(int attribute) {
    if (attribute == 0) {
        return data_020c69bc;
    }
    return DialogText_Get(attribute + 530);
}

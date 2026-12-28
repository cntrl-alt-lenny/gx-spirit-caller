extern char gEmptyText[];
extern char *DialogText_Get(int index);

char *Card_GetAttributeName(int attribute) {
    if (attribute == 0) {
        return gEmptyText;
    }
    return DialogText_Get(attribute + 530);
}

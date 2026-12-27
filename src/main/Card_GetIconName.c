extern char data_020c6a9c[];
extern char *DialogText_Get(int index);

char *Card_GetIconName(int icon) {
    if (icon == 0) {
        return data_020c6a9c;
    }
    return DialogText_Get(icon + 570);
}

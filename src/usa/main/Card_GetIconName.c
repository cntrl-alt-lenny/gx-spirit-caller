extern char gEmptyText[];
extern char *DialogText_Get(int index);

char *Card_GetIconName(int icon) {
    if (icon == 0) {
        return gEmptyText;
    }
    return DialogText_Get(icon + 570);
}

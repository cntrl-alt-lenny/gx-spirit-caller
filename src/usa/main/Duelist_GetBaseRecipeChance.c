extern char *GetSystemWork(void);
extern char data_020b5a8c[];

int Duelist_GetBaseRecipeChance(int duelist) {
    char *entry;
    (void)GetSystemWork();
    entry = data_020b5a8c + duelist * 7;
    return (signed char)entry[4];
}

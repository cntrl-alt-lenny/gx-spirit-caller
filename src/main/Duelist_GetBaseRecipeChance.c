extern char *GetSystemWork(void);
extern char data_020b5b80[];

int Duelist_GetBaseRecipeChance(int duelist) {
    char *entry;
    (void)GetSystemWork();
    entry = data_020b5b80 + duelist * 7;
    return (signed char)entry[4];
}

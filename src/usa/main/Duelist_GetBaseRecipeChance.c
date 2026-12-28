struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);
extern char gDuelistParams[];

int Duelist_GetBaseRecipeChance(int duelist) {
    char *entry;
    (void)GetSystemWork();
    entry = gDuelistParams + duelist * 7;
    return (signed char)entry[4];
}

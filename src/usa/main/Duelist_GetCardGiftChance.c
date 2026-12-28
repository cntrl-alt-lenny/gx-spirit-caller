extern char gDuelistParams[];
struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);
extern int Duelist_GetDuelCount(int duelist);
extern int Spirit_GetEffect(int id);

int Duelist_GetCardGiftChance(int duelist) {
    int value;
    int result;
    char *entry;

    GetSystemWork();
    entry = gDuelistParams + duelist * 7;
    value = (signed char)entry[5];
    if (value + (Duelist_GetDuelCount(duelist) >> 1) > 30) {
        value = 30;
    } else {
        value += Duelist_GetDuelCount(duelist) >> 1;
    }
    result = Spirit_GetEffect(10);
    result += value;
    return result;
}

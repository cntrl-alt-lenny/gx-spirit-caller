extern int Duelist_GetPerson(int duelist);
extern unsigned int Recipe_GetNumberOfPerson(int person);
extern int Recipe_IsAvailable(int group, int index);
extern void Recipe_SetAvailable(int group, int index, int available);

int Recipe_UnlockOfDuelist(int duelist) {
    int index;

    index = Recipe_GetNumberOfPerson(Duelist_GetPerson(duelist)) - 1;
    if (index < 0) {
        return 0;
    }
    if (Recipe_IsAvailable(1, index) != 0) {
        return 0;
    }
    Recipe_SetAvailable(1, index, 1);
    return 1;
}

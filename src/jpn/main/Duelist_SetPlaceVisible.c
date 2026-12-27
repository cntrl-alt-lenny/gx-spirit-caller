/* Record the mail reward for the person shared by this duelist's variants. */
extern char *GetSystemWork(void);
extern int Duelist_GetPerson(int duelist);

void Duelist_SetPlaceVisible(int duelist, int value) {
    char *system = GetSystemWork();
    int person = Duelist_GetPerson(duelist);
    int *flags = (int *)(system + (person - 1) * 24 + 0x10);
    *flags = (*flags & ~1) | (value & 1);
}

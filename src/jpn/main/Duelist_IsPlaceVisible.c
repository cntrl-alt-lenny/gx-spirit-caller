/* Bit zero is set after the mail reward. Separate shifts keep the original instructions. */
extern char *GetSystemWork(void);
extern int Duelist_GetPerson(int duelist);

int Duelist_IsPlaceVisible(int duelist) {
    int left;
    char *system = GetSystemWork();
    int person = Duelist_GetPerson(duelist);
    unsigned int right;
    int shift;
    unsigned flags = *((unsigned *) ((system + ((person - 1) * 24)) + 16));
    left = (shift = 31);
    right = shift;
    return (flags << left) >> right;
}

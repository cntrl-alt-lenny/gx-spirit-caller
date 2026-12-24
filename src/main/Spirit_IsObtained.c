/* Spirit_IsObtained: test bit (ret-68) of the +0xa74 mask word in the shared mode
 * global. Recipe: write the AND as `(1 << n) & field` (mask first) so the
 * field lands in r0 (the return reg); `field & (1 << n)` swaps the alloc. */
extern char gSave[];
extern int Duelist_GetPerson(int);

int Spirit_IsObtained(int arg0) {
    int n = Duelist_GetPerson(arg0) - 68;
    return (1 << n) & *(int *)(gSave + 0xa74);
}

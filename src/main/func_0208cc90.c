/* func_0208cc90: thunk — `disableBankForX_(gVramBankState)`. */

extern int disableBankForX_(void *p);
extern char gVramBankState[];

int func_0208cc90(void) {
    return disableBankForX_(gVramBankState);
}

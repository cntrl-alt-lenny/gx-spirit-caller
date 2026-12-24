/* func_0208cba8: thunk — `disableBankForX_(gVramBankState)`. */

extern int disableBankForX_(void *p);
extern char gVramBankState[];

int func_0208cba8(void) {
    return disableBankForX_(gVramBankState);
}

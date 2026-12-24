/* func_0208cb20: read u16 at gVramBankState+0xe. */

extern char gVramBankState[];

unsigned int func_0208cb20(void) {
    return *(unsigned short *)(gVramBankState + 0xe);
}

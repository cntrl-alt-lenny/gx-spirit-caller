extern char *DwcMatch_GetWork(void);
extern void DwcMatch_Fail(int kind, int detail);

int func_02049910(int a0) {
    char *p;
    if (a0 != 0) {
        return 1;
    }
    p = DwcMatch_GetWork();
    if (*(unsigned char *)(p + 0x15) != 3) {
        p = DwcMatch_GetWork();
        (*(unsigned char *)(p + 0x17d))++;
    }
    p = DwcMatch_GetWork();
    if (*(unsigned char *)(p + 0x15) == 3) {
        goto tail;
    }
    p = DwcMatch_GetWork();
    if (*(unsigned char *)(p + 0x17d) < 5) {
        goto ret1;
    }
tail:
    DwcMatch_Fail(6, 0xfffeae6c);
    return 0;
ret1:
    return 1;
}

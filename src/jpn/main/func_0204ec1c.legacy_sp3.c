extern void *DwcMatch_GetWork(void);
extern int func_02064f10(int addr, int port, int buf);
extern int func_02068cdc(int a, int host, unsigned short port, int d);
extern int DwcMatch_CheckBrowserResult(int code);
extern void DwcMatch_HandleNatResult(int code, int unused, void *info, void *self);
extern void func_02049cf8(void);
extern int func_0206249c(int a);
extern int GsNat_StartNegotiation(int a, int b, int c, void *d, void *e, void *f);

int func_0204ec1c(void *self) {
    int i;
    int r = 3;

    if (*(unsigned char *)self == 0) {
        void *g = DwcMatch_GetWork();
        int x = func_02064f10(*(int *)((char *)self + 0x4), 0, 0);
        if (DwcMatch_CheckBrowserResult(func_02068cdc(*(int *)((char *)g + 0xe4), x,
                                        *(unsigned short *)((char *)self + 0x2),
                                        *(int *)((char *)self + 0x8))) != 0) {
            return 2;
        }
    }

    for (i = 0; i < 5; i++) {
        int v = func_0206249c(*(int *)(*(int **)((char *)DwcMatch_GetWork() + 0x4)));
        r = GsNat_StartNegotiation(v, *(int *)((char *)self + 0x8), *(unsigned char *)self,
                           func_02049cf8, DwcMatch_HandleNatResult, self);
        if (r == 0) {
            return r;
        }
        if (r != 3) {
            return r;
        }
    }
    return r;
}

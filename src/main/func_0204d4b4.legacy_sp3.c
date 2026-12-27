/* func_0204d4b4: make player `a` (address b, port c) the current connection
 * attempt: remember it, append it to the three tables behind the current
 * count, and tell every player already in the tables about it. */
typedef struct Mgr Mgr;

typedef struct {
    char pad0[0x10];
    Mgr *mgr;
    unsigned char count;
    char pad15[2];
    unsigned char f17;
    char pad18[8];
    int f20;
    int f24[32];
    unsigned short fa4[40];
    int ff4[48];
    unsigned short f1b4;
    int f1b8;
    int f1bc;
    char pad1c0[8];
    int f1c8;
    char pad1cc[0x38];
    int f204;
    char pad208[0xc8];
    unsigned char f2d0[32];
} State;

extern State *DwcMatch_GetWork(void);
extern void func_0204b034(int keep_start);
extern int func_0204b300(void);
extern int DwcMatch_SendMatchCommand(unsigned char type, void *arg1, int arg2, int arg3, const int *values, int count);
extern void GsReport_ReportStateChange(Mgr *m);

int func_0204d4b4(int a, int b, int c) {
    int args[2];
    int i;
    int result;

    if (DwcMatch_GetWork()->f17 != 0 && a == DwcMatch_GetWork()->f20) return 0;
    DwcMatch_GetWork()->f17 = 1;
    DwcMatch_GetWork()->f20 = a;
    DwcMatch_GetWork()->f1bc = 0;
    DwcMatch_GetWork()->f1c8 = 0;
    GsReport_ReportStateChange(DwcMatch_GetWork()->mgr);
    DwcMatch_GetWork()->f204 = 0;
    DwcMatch_GetWork()->ff4[DwcMatch_GetWork()->count + 1] = a;
    DwcMatch_GetWork()->f24[DwcMatch_GetWork()->count + 1] = b;
    DwcMatch_GetWork()->fa4[DwcMatch_GetWork()->count + 1] = c;
    DwcMatch_GetWork()->f1b8 = b;
    DwcMatch_GetWork()->f1b4 = c;
    DwcMatch_GetWork()->f2d0[DwcMatch_GetWork()->count + 1] = func_0204b300();
    args[0] = a;
    args[1] = DwcMatch_GetWork()->f2d0[DwcMatch_GetWork()->count + 1];
    for (i = 1; i <= DwcMatch_GetWork()->count; i++) {
        result = DwcMatch_SendMatchCommand(7, (void *)DwcMatch_GetWork()->ff4[i], DwcMatch_GetWork()->f24[i],
            DwcMatch_GetWork()->fa4[i], args, 2);
        if (result != 0) return result;
    }
    func_0204b034(1);
    return 0;
}

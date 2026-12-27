/* func_0204d440: make player `a` (address b, port c) the current connection
 * attempt: remember it, append it to the three tables behind the current
 * count, and tell every player already in the tables about it. */
#include "../game/match_record.h"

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
    int ff4[46];
    unsigned short f1ac;
    int f1b0;
    int f1b4;
    char pad1b8[8];
    int f1c0;
    char pad1c4[0x38];
    int f1fc;
    char pad200[0xc8];
    unsigned char f2c8[32];
} State;

extern void func_0204afc0(int keep_start);
extern int func_0204b28c(void);
extern int func_0204ea5c(unsigned char type, void *arg1, int arg2, int arg3, const int *values, int count);
extern void GsReport_ReportStateChange(Mgr *m);

int func_0204d440(int a, int b, int c) {
    int args[2];
    int i;
    int result;

    if (DwcMatch_GetWork()->unk17 != 0 && a == DwcMatch_GetWork()->unk20) return 0;
    DwcMatch_GetWork()->unk17 = 1;
    DwcMatch_GetWork()->unk20 = a;
    DwcMatch_GetWork()->unk1b4 = 0;
    DwcMatch_GetWork()->unk1c0 = 0;
    GsReport_ReportStateChange(((State *)DwcMatch_GetWork())->mgr);
    DwcMatch_GetWork()->unk1fc = 0;
    DwcMatch_GetWork()->unkf4[DwcMatch_GetWork()->unk14 + 1] = a;
    DwcMatch_GetWork()->unk24[DwcMatch_GetWork()->unk14 + 1] = b;
    DwcMatch_GetWork()->unka4[DwcMatch_GetWork()->unk14 + 1] = c;
    DwcMatch_GetWork()->unk1b0 = b;
    DwcMatch_GetWork()->unk1ac = c;
    DwcMatch_GetWork()->unk2c8[DwcMatch_GetWork()->unk14 + 1] = func_0204b28c();
    args[0] = a;
    args[1] = DwcMatch_GetWork()->unk2c8[DwcMatch_GetWork()->unk14 + 1];
    for (i = 1; i <= DwcMatch_GetWork()->unk14; i++) {
        result = func_0204ea5c(7, (void *)DwcMatch_GetWork()->unkf4[i], DwcMatch_GetWork()->unk24[i],
            DwcMatch_GetWork()->unka4[i], args, 2);
        if (result != 0) return result;
    }
    func_0204afc0(1);
    return 0;
}

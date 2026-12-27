#include "../game/match_record.h"

extern int func_0206249c(int);
extern int func_020624b4(int);
extern int GsReport_InitReporting(void *, int, int, int, int, int, int, void *, void *, void *, void *, void *, void *, int);
extern int func_0204a998(int);
extern void func_020675c8(int, void *);
extern int func_020675f8(int, void *);
extern int func_020675e0(int, void *);
extern void GsReport_ReportStateChange(int);
extern void func_02049cfc(void);
extern void func_02049e10(void);
extern void func_02049ec4(void);
extern void func_02049eec(void);
extern int func_02049ef8(void);
extern void func_02049f00(void);
extern void func_02049fa8(void);
extern void func_02049fac(void);
extern void func_02049fb0(void);

#define W(o) (*(int *)((char *)DwcMatch_GetWork() + (o)))

int func_020515a4(int arg) {
    int i;
    int ret;
    if (W(0x10) != 0) {
        return 0;
    }
    DwcMatch_GetWork()->unk1f8 = arg;
    for (i = 0; i < 5; i++) {
        char *a = (char *)DwcMatch_GetWork();
        int x = func_0206249c(*(int *)W(4));
        int y = func_020624b4(*(int *)W(4));
        MatchRecord *b = DwcMatch_GetWork();
        ret = GsReport_InitReporting(a + 0x10, x, y, b->unk2ec, DwcMatch_GetWork()->unk2f0, 1, 1,
                            func_02049fb0, func_02049fac, func_02049fa8, func_02049f00, func_02049ef8, func_02049eec, 0);
        (void)0;
        if (ret == 0) break;
        if (ret != 3 || i == 4) {
            func_0204a998(ret);
            return ret;
        }
    }
    DwcMatch_GetWork()->unk1c = 0;
    *(short *)((char *)DwcMatch_GetWork() + 0x1a) = 0;
    func_020675c8(W(0x10), func_02049ec4);
    func_020675f8(W(0x10), func_02049e10);
    func_020675e0(W(0x10), func_02049cfc);
    GsReport_ReportStateChange(W(0x10));
    return ret;
}

#include "../game/match_record.h"

extern int func_0204b20c(int target);
extern void *func_0204cdc8(int a0);
/* The original consumes r0; both dispatch targets return int. */
extern int DwcMatch_CheckCommandResult(int a0);
extern int Gp_IsBuddy(void *self, int unused1);
typedef struct Mgr Mgr;
extern void GsReport_ReportStateChange(Mgr *m);
extern unsigned char data_0219dbac[];
#define W(p,o) (*(int *)((char *)(p)+(o)))
#define B(p,o) (*(unsigned char *)((char *)(p)+(o)))
int func_0204d600(int a, int b, int c, int d, int e) {
    int result;
    void *p;
    switch (DwcMatch_GetWork()->mode) {
    case 1:
        if (Gp_IsBuddy(DwcMatch_GetWork()->unk0,a) == 0) { result = 0xff; break; }
        if (func_0204b20c(a) == 0) { result = 3; break; }
    case 0:
        if (d != DwcMatch_GetWork()->mode || DwcMatch_GetWork()->unk1a1 != 0 ||
            (p = DwcMatch_GetWork(), B(p,0x14) == DwcMatch_GetWork()->unk16) ||
            (DwcMatch_GetWork()->unk17 != 0 &&
             (p = DwcMatch_GetWork(), W(p,0x20) == DwcMatch_GetWork()->unk1f8))) {
            result = 3;
            if (DwcMatch_GetWork()->mode == 0 && W(DwcMatch_GetWork()->unk10,0xb4) == 0 &&
                DwcMatch_GetWork()->unk17 != 0 &&
                (p = DwcMatch_GetWork(), W(p,0x20) == DwcMatch_GetWork()->unk1f8)) {
                GsReport_ReportStateChange(DwcMatch_GetWork()->unk10);
            }
            break;
        }
        if (!((DwcMatch_GetWork()->state == 3 || DwcMatch_GetWork()->state == 4) &&
            (DwcMatch_GetWork()->unk1c != 0 || DwcMatch_GetWork()->unk1a != 0) &&
            (b != 0 || c != 0))) { result = 4; break; }
        {
            if (DwcMatch_GetWork()->unk1fc != 0) {
                if (a == DwcMatch_GetWork()->unk1fc) {
                    if (e != 0 || (DwcMatch_GetWork()->unk1f8 < a && a != DwcMatch_GetWork()->unk200)) result = 2;
                    else result = 0xff;
                } else {
                    if (e != 0 || (DwcMatch_GetWork()->unk1f8 < a && DwcMatch_GetWork()->unk200 == 0)) {
                        if (DwcMatch_CheckCommandResult((int)func_0204cdc8(DwcMatch_GetWork()->unk1fc)) != 0) return 0xff;
                        result = 2;
                    } else result = 3;
                }
            } else result = 2;
        }
        break;
    case 2:
        if (Gp_IsBuddy(DwcMatch_GetWork()->unk0,a) == 0) { result = 0xff; break; }
        if (!(d == 3 && (p = DwcMatch_GetWork(), B(p,0x14) != DwcMatch_GetWork()->unk16))) { result = 3; break; }
        {
            if (data_0219dbac[0] == 1 && data_0219dbac[1] == 1) { result = 0x13; break; }
            if (!(DwcMatch_GetWork()->state == 10 &&
                (DwcMatch_GetWork()->unk1c != 0 || DwcMatch_GetWork()->unk1a != 0) &&
                (b != 0 || c != 0))) { result = 4; break; }
            result = 2;
        }
        break;
    }
    return result;
}

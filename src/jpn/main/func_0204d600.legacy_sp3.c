#include "../game/match_record.h"

extern int func_0204b20c(int target);
extern void *func_0204cdc8(int a0);
/* The original consumes r0; both dispatch targets return int. */
extern int func_0204d3c4(int a0);
extern int func_02055654(void *self, int unused1);
typedef struct Mgr Mgr;
extern void func_02067368(Mgr *m);
extern unsigned char data_0219dbac[];
#define W(p,o) (*(int *)((char *)(p)+(o)))
#define B(p,o) (*(unsigned char *)((char *)(p)+(o)))
int func_0204d600(int a, int b, int c, int d, int e) {
    int result;
    void *p;
    switch (func_0204987c()->mode) {
    case 1:
        if (func_02055654(func_0204987c()->unk0,a) == 0) { result = 0xff; break; }
        if (func_0204b20c(a) == 0) { result = 3; break; }
    case 0:
        if (d != func_0204987c()->mode || func_0204987c()->unk1a1 != 0 ||
            (p = func_0204987c(), B(p,0x14) == func_0204987c()->unk16) ||
            (func_0204987c()->unk17 != 0 &&
             (p = func_0204987c(), W(p,0x20) == func_0204987c()->unk1f8))) {
            result = 3;
            if (func_0204987c()->mode == 0 && W(func_0204987c()->unk10,0xb4) == 0 &&
                func_0204987c()->unk17 != 0 &&
                (p = func_0204987c(), W(p,0x20) == func_0204987c()->unk1f8)) {
                func_02067368(func_0204987c()->unk10);
            }
            break;
        }
        if (!((func_0204987c()->state == 3 || func_0204987c()->state == 4) &&
            (func_0204987c()->unk1c != 0 || func_0204987c()->unk1a != 0) &&
            (b != 0 || c != 0))) { result = 4; break; }
        {
            if (func_0204987c()->unk1fc != 0) {
                if (a == func_0204987c()->unk1fc) {
                    if (e != 0 || (func_0204987c()->unk1f8 < a && a != func_0204987c()->unk200)) result = 2;
                    else result = 0xff;
                } else {
                    if (e != 0 || (func_0204987c()->unk1f8 < a && func_0204987c()->unk200 == 0)) {
                        if (func_0204d3c4((int)func_0204cdc8(func_0204987c()->unk1fc)) != 0) return 0xff;
                        result = 2;
                    } else result = 3;
                }
            } else result = 2;
        }
        break;
    case 2:
        if (func_02055654(func_0204987c()->unk0,a) == 0) { result = 0xff; break; }
        if (!(d == 3 && (p = func_0204987c(), B(p,0x14) != func_0204987c()->unk16))) { result = 3; break; }
        {
            if (data_0219dbac[0] == 1 && data_0219dbac[1] == 1) { result = 0x13; break; }
            if (!(func_0204987c()->state == 10 &&
                (func_0204987c()->unk1c != 0 || func_0204987c()->unk1a != 0) &&
                (b != 0 || c != 0))) { result = 4; break; }
            result = 2;
        }
        break;
    }
    return result;
}

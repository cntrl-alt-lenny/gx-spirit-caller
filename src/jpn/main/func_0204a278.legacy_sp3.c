#include "../game/match_record.h"

typedef unsigned char u8;
typedef struct {
    u8 pad0[0xd];
    u8 count;
    u8 pad1[0x7];
    u8 mode;
    u8 pad2[0xcd];
    void *list;
    u8 pad3[0xc];
    int ids[1];
} Ctx;
typedef struct {
    u8 pad0[0x46c];
    int (*cb)(int, int);
    int cbarg;
} Ctx2;
extern int func_02068c44(void *list);
extern void *func_02068c54(void *list, int i);
extern int func_020689ac(void *obj, void *d, int z);
extern void func_02068cb0(void *list, void *obj);
extern void func_02068aa8(void *obj, void *d, int v);
extern void func_02068c34(void *list, int a, void *d, int b);
extern int func_02045948(int v);
extern char data_020ff894[];
extern char data_020ff8a0[];

int func_0204a278(int arg) {
    int found;
    int d;
    int flag = 0;
    int i = 0;
    int k;
    void *obj;
    for (; i < func_02068c44(((Ctx *)DwcMatch_GetWork())->list); i++) {
        obj = func_02068c54(((Ctx *)DwcMatch_GetWork())->list, i);
        if (DwcMatch_GetWork()->mode == 0) {
            d = func_020689ac(obj, data_020ff8a0, 0);
            found = 0;
            for (k = 1; k <= DwcMatch_GetWork()->count; k++) {
                if (d == DwcMatch_GetWork()->unkf4[k]) {
                    func_02068cb0(((Ctx *)DwcMatch_GetWork())->list, obj);
                    found = 1;
                    i--;
                    break;
                }
            }
            if (found) continue;
        }
        if (((Ctx2 *)DwcMatch_GetWork())->cb != 0) {
            Ctx2 *p = ((Ctx2 *)DwcMatch_GetWork());
            int v = p->cb(i, DwcMatch_GetWork()->unk470);
            if (v > 0) {
                if (v > 0x7fffff) v = 0x7fffff;
                func_02068aa8(obj, data_020ff894, func_02045948(0x100) | (v << 8));
            } else {
                func_02068cb0(((Ctx *)DwcMatch_GetWork())->list, obj);
                flag = 1;
                i--;
            }
        } else {
            func_02068aa8(obj, data_020ff894, func_02045948(0x80));
        }
    }
    if (arg != 0 && func_02068c44(((Ctx *)DwcMatch_GetWork())->list) != 0) {
        func_02068c34(((Ctx *)DwcMatch_GetWork())->list, 0, data_020ff894, 0);
    }
    if (flag != 0 && func_02068c44(((Ctx *)DwcMatch_GetWork())->list) == 0) return 0;
    return 1;
}

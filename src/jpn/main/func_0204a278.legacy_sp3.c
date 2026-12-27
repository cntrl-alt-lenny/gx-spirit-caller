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
extern int GsBrowser_GetServerCount(void *list);
extern void *GsBrowser_GetServer(void *list, int i);
extern int GsServer_GetIntField(void *obj, void *d, int z);
extern void GsBrowser_RemoveServer(void *list, void *obj);
extern void func_02068aa8(void *obj, void *d, int v);
extern void func_02068c34(void *list, int a, void *d, int b);
extern int Dwc_GetRandomValue(int v);
extern char data_020ff894[];
extern char data_020ff8a0[];

int func_0204a278(int arg) {
    int found;
    int d;
    int flag = 0;
    int i = 0;
    int k;
    void *obj;
    for (; i < GsBrowser_GetServerCount(((Ctx *)DwcMatch_GetWork())->list); i++) {
        obj = GsBrowser_GetServer(((Ctx *)DwcMatch_GetWork())->list, i);
        if (DwcMatch_GetWork()->mode == 0) {
            d = GsServer_GetIntField(obj, data_020ff8a0, 0);
            found = 0;
            for (k = 1; k <= DwcMatch_GetWork()->count; k++) {
                if (d == DwcMatch_GetWork()->unkf4[k]) {
                    GsBrowser_RemoveServer(((Ctx *)DwcMatch_GetWork())->list, obj);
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
                func_02068aa8(obj, data_020ff894, Dwc_GetRandomValue(0x100) | (v << 8));
            } else {
                GsBrowser_RemoveServer(((Ctx *)DwcMatch_GetWork())->list, obj);
                flag = 1;
                i--;
            }
        } else {
            func_02068aa8(obj, data_020ff894, Dwc_GetRandomValue(0x80));
        }
    }
    if (arg != 0 && GsBrowser_GetServerCount(((Ctx *)DwcMatch_GetWork())->list) != 0) {
        func_02068c34(((Ctx *)DwcMatch_GetWork())->list, 0, data_020ff894, 0);
    }
    if (flag != 0 && GsBrowser_GetServerCount(((Ctx *)DwcMatch_GetWork())->list) == 0) return 0;
    return 1;
}

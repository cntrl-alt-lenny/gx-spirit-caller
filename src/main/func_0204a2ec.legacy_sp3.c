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
    u8 pad0[0x474];
    int (*cb)(int, int);
    int cbarg;
} Ctx2;
extern void *DwcMatch_GetWork(void);
extern int GsBrowser_GetServerCount(void *list);
extern void *GsBrowser_GetServer(void *list, int i);
extern int GsServer_GetIntField(void *self, void *name, int fallback);
extern void GsBrowser_RemoveServer(void *browser, void *server);
extern void func_02068b1c(void *obj, void *d, int value);
extern void func_02068ca8(void *list, int a, void *d, int b);
extern int Dwc_GetRandomValue(int limit);
extern char data_020ff974[];
extern char data_020ff980[];

#define C ((Ctx *)DwcMatch_GetWork())
#define C2 ((Ctx2 *)DwcMatch_GetWork())

int func_0204a2ec(int arg) {
    int found;
    int d;
    int flag = 0;
    int i = 0;
    int k;
    void *obj;
    for (; i < GsBrowser_GetServerCount(C->list); i++) {
        obj = GsBrowser_GetServer(C->list, i);
        if (C->mode == 0) {
            d = GsServer_GetIntField(obj, data_020ff980, 0);
            found = 0;
            for (k = 1; k <= C->count; k++) {
                if (d == C->ids[k]) {
                    GsBrowser_RemoveServer(C->list, obj);
                    found = 1;
                    i--;
                    break;
                }
            }
            if (found) continue;
        }
        if (C2->cb != 0) {
            Ctx2 *p = C2;
            int v = p->cb(i, ((Ctx2 *)DwcMatch_GetWork())->cbarg);
            if (v > 0) {
                if (v > 0x7fffff) v = 0x7fffff;
                func_02068b1c(obj, data_020ff974, Dwc_GetRandomValue(0x100) | (v << 8));
            } else {
                GsBrowser_RemoveServer(C->list, obj);
                flag = 1;
                i--;
            }
        } else {
            func_02068b1c(obj, data_020ff974, Dwc_GetRandomValue(0x80));
        }
    }
    if (arg != 0 && GsBrowser_GetServerCount(C->list) != 0) {
        func_02068ca8(C->list, 0, data_020ff974, 0);
    }
    if (flag != 0 && GsBrowser_GetServerCount(C->list) == 0) return 0;
    return 1;
}

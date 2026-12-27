#include <nitro/mi.h>
#include <runtime/string.h>

typedef struct {
    int f0;
    char name[0x20];
    int f24;
    int f28;
    int f2c;
    void *f30;
    void *f34;
    int f38;
} Req;

typedef struct {
    char pad0[0x74];
    char *w74;
    int w78;
    int w7c;
    int w80;
    char pad84[0xc];
    unsigned int w90;
    char pad94[0x100 - 0x94];
    char pad100[0x6a];
    unsigned short h16a;
} Obj;

extern int LoadQueue_AddOrReplace(Req *entry);
extern void Script_FinishModelLoad(void *p);

int Script_QueueModelLoad(Obj *object) {
    Req r;
    int c;
    int v;

    if (object->w74 != 0) {
        Fill32(0, &r, 0x3c);
        r.f0 = 0;
        strcpy(r.name, object->w74);
        v = object->w7c;
        c = 1;
        if (v >= 0) {
            if (!(object->w90 & 1)) {
                c = 0;
            }
        }
        if (c) {
            v = -1;
        }
        r.f24 = v;
        v = object->w80;
        c = 1;
        if (v >= 0) {
            if (!(object->w90 & 2)) {
                c = 0;
            }
        }
        if (c) {
            v = -1;
        }
        r.f28 = v;
        r.f30 = Script_FinishModelLoad;
        r.f34 = object;
        if (!(r.f24 < 0 && r.f28 < 0)) {
            LoadQueue_AddOrReplace(&r);
            object->h16a |= 0x400;
        }
    }
    return 1;
}

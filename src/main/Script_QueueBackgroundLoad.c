#include <nitro/mi.h>
#include <runtime/string.h>

typedef struct {
    int f0;
    char name[0x20];
    int f24;
    int f28;
    void *f2c;
    void *f30;
    void *f34;
    int f38;
} Req;

typedef struct {
    char pad0[0xc];
    int w0c;
    short h10;
} Sub;

typedef struct {
    char pad0[0x68];
    char *w68;
    char pad6c[0x8c - 0x6c];
    Sub sub;
    char pad_a[0xde - 0x8c - sizeof(Sub)];
    unsigned short hde;
} Obj;

extern int LoadQueue_AddOrReplace(Req *entry);
extern void Script_FinishBackgroundLoad(void *arg);

int Script_QueueBackgroundLoad(Obj *object) {
    Req r;
    Sub *s = &object->sub;
    if (object->w68 != 0) {
        Fill32(0, &r, 0x3c);
        r.f0 = 1;
        strcpy(r.name, object->w68);
        r.f2c = s;
        r.f24 = s->w0c;
        r.f28 = s->h10;
        r.f30 = Script_FinishBackgroundLoad;
        r.f34 = object;
        if (!(r.f24 < 0 && r.f28 < 0)) {
            LoadQueue_AddOrReplace(&r);
            object->hde |= 0x10;
        }
    }
    return 1;
}

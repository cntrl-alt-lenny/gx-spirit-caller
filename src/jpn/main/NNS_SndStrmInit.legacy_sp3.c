#include <nnsys/fnd.h>

struct Obj {
    int pad0;
    int pad4;
    void (*f8)(void *a0);
    struct Obj *fc;
    int pad10;
    void (*f14)(void *p);
    struct Obj *f18;
    char pad1c[8];
    unsigned f24;
    char pad28[0x1c];
    int f44;
    int f48;
};

extern int data_021a5054;
extern char data_021a5058[];
extern void EndSleep_stream(void *p);
extern void BeginSleep_stream(void *a0);

void NNS_SndStrmInit(struct Obj *o)
{
    if (data_021a5054 == 0) {
        NNS_FndInitList(data_021a5058, 0);
        data_021a5054 = 1;
    }
    o->f8 = BeginSleep_stream;
    o->fc = o;
    o->f14 = EndSleep_stream;
    o->f18 = o;
    o->f44 = 0;
    o->f48 = 0;
    o->f24 &= ~1;
    o->f24 &= ~2;
}

#include <nitro/snd.h>

typedef struct { char pad[0x1c]; int f1c; } Inner;
typedef struct {
    char pad0[4];
    Inner *p;
    char pad8[0x24];
    char f2c;
    char pad2d[2];
    char f2f;
    int f30;
    char pad34[8];
    unsigned char f3c;
} Obj;
extern void SND_PrepareSeq(int a);
extern void SND_SetTrackAllocatableChannel(int a, int b, int c);
extern void InitPlayer(Obj *o);

void NNSi_SndPlayerStartSeq(Obj *o)
{
    Inner *p = o->p;
    SND_PrepareSeq(o->f3c);
    if (p->f1c != 0) {
        SND_SetTrackAllocatableChannel(o->f3c, 0xffff, p->f1c);
    }
    InitPlayer(o);
    o->f30 = SND_GetCurrentCommandTag();
    o->f2f = 1;
    o->f2c = 1;
}

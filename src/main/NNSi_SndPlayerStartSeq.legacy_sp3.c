#include <nitro/snd.h>

typedef struct {
    char pad[0x1c];
    int f1c;
} Inner;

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

extern void SND_PrepareSeq(int player, int, int, int);
extern void SND_SetTrackAllocatableChannel(int player, int tracks, int channels);
extern void InitPlayer(Obj *o);

void NNSi_SndPlayerStartSeq(Obj *o, int arg1, int arg2, int arg3) {
    Inner *p = o->p;

    SND_PrepareSeq(o->f3c, arg1, arg2, arg3);
    if (p->f1c != 0) {
        SND_SetTrackAllocatableChannel(o->f3c, 0xffff, p->f1c);
    }
    InitPlayer(o);
    o->f30 = SND_GetCurrentCommandTag();
    o->f2f = 1;
    o->f2c = 1;
}

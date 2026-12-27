typedef struct Obj Obj;
struct Func0208758cSelf;

typedef struct {
    int current;
    int target;
    unsigned short step_incr;
    unsigned short frames_left;
    int _reserved;
} anim_linear_t;

typedef struct Entry {
    int handle;
    void *obj;
    void *extra;
    char pad0c[0x28];
    unsigned int id;
    char pad38[8];
    anim_linear_t fade;
    char pad50[0xc];
    struct Entry *linked;
    char pad60[8];
    unsigned short flags;
    signed char slot;
    char pad6b[2];
    signed char index;
    signed char same;
    signed char group;
    char pad70[4];
    short f74;
    char pad76[2];
} Entry;

extern void func_02035ff4(unsigned char *obj);
extern void func_02036060(void);
extern void func_02036c68(void);
extern void func_02036c6c(Entry *p, int clear);
extern int func_0203724c(void);
extern int func_020386f4(anim_linear_t *obj, int target, unsigned short frames);
extern void func_0203c58c(void **p, int unused1);
extern void func_02087444(Obj *o);
extern void NNS_SndWaveOutStop(struct Func0208758cSelf *self);
extern void NNS_SndWaveOutFreeChannel(unsigned int *p);
/* Both wrappers forward r1 to their callees (SND_SetPlayerChannelPriority and
 * NNSi_SndPlayerStopSeq). */
extern void func_02087e2c(unsigned char **pp, int value);
extern void NNS_SndHandleReleaseSeq(int **pp);
extern void NNS_SndPlayerStopSeq(void **handle, int frames);

void Sound_StopEntry(Entry *p, unsigned short frames) {
    int kind;

    if (p->slot < 0) return;
    if (p->flags & 0x4003) frames = 0;
    p->flags &= ~0x101f;
    kind = (p->id >> 20) & 15;
    if (frames == 0) {
        switch (kind) {
        case 1:
            NNS_SndPlayerStopSeq(&p->obj, 0);
            NNS_SndHandleReleaseSeq((int **)&p->obj);
            func_02036060();
            func_02035ff4((unsigned char *)p);
            break;
        case 3:
            NNS_SndPlayerStopSeq(&p->obj, 0);
            NNS_SndHandleReleaseSeq((int **)&p->obj);
            func_02036060();
            func_02035ff4((unsigned char *)p);
            break;
        case 2:
            NNS_SndPlayerStopSeq(&p->obj, 0);
            NNS_SndHandleReleaseSeq((int **)&p->obj);
            func_02036060();
            func_02035ff4((unsigned char *)p);
            break;
        case 4:
            func_0203c58c(&p->obj, 0);
            func_02035ff4((unsigned char *)p);
            break;
        case 5:
            NNS_SndWaveOutStop(p->obj);
            NNS_SndWaveOutFreeChannel(p->obj);
            func_02087444(p->obj);
            break;
        }
        func_02036c6c(p, 1);
        p->slot = -1;
        p->handle = 0;
        p->index = p->same = -1;
        p->group = -1;
        p->f74 = 0;
        p->id = 0;
        p->flags = 0;
        p->extra = p->linked = 0;
        func_0203724c();
        func_02036c68();
    } else {
        p->flags |= 0x400;
        switch (kind) {
        case 1:
        case 2:
        case 3:
            NNS_SndPlayerStopSeq(&p->obj, frames);
            func_02087e2c((unsigned char **)&p->obj, 0);
            break;
        case 4:
            func_0203c58c(&p->obj, frames);
            break;
        case 5:
            func_020386f4(&p->fade, 0, frames);
            break;
        }
    }
}

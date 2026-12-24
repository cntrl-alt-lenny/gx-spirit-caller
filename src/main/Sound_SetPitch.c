typedef struct {
    int            current;
    int            target;
    unsigned short step_incr;
    unsigned short frames_left;
} anim_020380dc_t;

typedef struct {
    char            _0[0x4];
    void           *handle;
    char            _8[0x4];
    anim_020380dc_t anim;
    short           base;
    char            _1a[0x1a];
    unsigned int    id;
    char            _38[0x30];
    unsigned short  flags;
} ent_020380dc_t;

extern ent_020380dc_t *Sound_FindEntry(int id);
extern int func_020386f4(void *obj, int target, int frames);
extern void NNS_SndPlayerSetTrackPitch(void **handle, unsigned int trackMask, int pitch);

int Sound_SetPitch(int id, int target, int frames, int relative) {
    ent_020380dc_t *e = Sound_FindEntry(id);

    if (e == 0) {
        return 0;
    }
    if (((e->id >> 20) & 0xf) == 4) {
        return 0;
    }
    if (relative != 0) {
        target += e->base;
    }
    if (frames != 0) {
        func_020386f4(&e->anim, target, frames);
    } else {
        e->base = target;
        if (!(e->flags & 0x6000)) {
            NNS_SndPlayerSetTrackPitch(&e->handle, 0xffff, target);
        }
    }
    return 1;
}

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
extern int func_020386a4(void *obj, int target, int frames);
extern void NNS_SndPlayerSetTrackPitch(void **handle, unsigned int trackMask, int pitch);

int Sound_SetPitch(int id, int target, int frames, int relative) {
    ent_020380dc_t *entry = Sound_FindEntry(id);

    if (entry == 0) {
        return 0;
    }
    if (((entry->id >> 20) & 0xf) == 4) {
        return 0;
    }
    if (relative != 0) {
        target += entry->base;
    }
    if (frames != 0) {
        func_020386a4(&entry->anim, target, frames);
    } else {
        entry->base = target;
        if (!(entry->flags & 0x6000)) {
            NNS_SndPlayerSetTrackPitch(&entry->handle, 0xffff, target);
        }
    }
    return 1;
}

typedef struct {
    int current;
    int target;
    unsigned short step_incr;
    unsigned short frames_left;
    int _reserved;
} anim_linear_t;

typedef struct {
    unsigned short value;
    char           _pad[0xe];
} level_02037ca0_t;

#include "../game/sound_state.h"

extern int Div(int num, int denom);
extern anim_linear_t gSoundCategoryVolumes[];
extern level_02037ca0_t gSoundCategoryVolumes_Scale[];

int Sound_ComputeEntryVolume(SoundEntry *e) {
    int kind = 0;
    int v;

    if (e->id & 0x1000000) {
        kind = 1;
        if (e->id & 0x2000000) {
            kind = 2;
        }
    }
    if (e->pauseVolume == 0) {
        return 0;
    }
    v = Div(e->volume * e->unk27, 0x7f);
    v = Div(v * (gSoundCategoryVolumes[kind].current >> 8), 0x7f);
    return Div(v * gSoundCategoryVolumes_Scale[kind].value, 0x7f);
}

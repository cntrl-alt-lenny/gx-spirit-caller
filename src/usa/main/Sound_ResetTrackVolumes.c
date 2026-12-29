#include "../game/sound_playback.h"

typedef struct SoundChannelFade {
    short f0;
    short f2;
    short f4;
    short f6;
} SoundChannelFade;

typedef struct {
    unsigned short active;
    unsigned short f2;
    SoundChannelFade             ch[0x10];
} group_020387c0_t;

extern group_020387c0_t gSoundTrackFades[];
extern void Sound_InitChannelFade(SoundChannelFade *p, int v);

void Sound_ResetTrackVolumes(unsigned int idx) {
    group_020387c0_t *g = &gSoundTrackFades[idx];

    g->active = 0;
    g->f2 = 0;
    for (idx = 0; idx < 0x10; idx++) {
        Sound_InitChannelFade(&g->ch[idx], 0x7f);
    }
}

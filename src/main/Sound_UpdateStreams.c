#include "game/library_objects.h"

typedef struct { int current, target; short step_incr, frames_left; } anim_020385f8_t;
typedef struct { char pad[0x1a]; unsigned char type; } Sound;
typedef struct {
    int f0;
    char obj[0x70];
    Sound *sound;
    char pad78[0x10];
    anim_020385f8_t f88, f94, fa0;
    char padac[4];
    unsigned short flags;
    char padb2[0xb];
    unsigned char volume;
    char padbe[6];
} Entry;
extern int data_0219d068;
extern Entry gSoundStreamPlayers[];
extern const short gSndVolumeTenthDb[128];
extern int Sound_StepLinearRamp(anim_020385f8_t *a);
extern void NNS_SndStrmSetVolume(SndStrm *strm, int volume);
extern void NNS_SndStrmSetChannelPan(SndStrm *stream, int channel, int pan);
void Sound_UpdateStreams(void) {
    int i;
    Entry *p = gSoundStreamPlayers;
    int changed;
    int v;
    if (data_0219d068 != 0) data_0219d068 = 0;
    for (i = 0; i < 8; i++, p++) {
        if (!(p->flags & 0x8000) || (p->flags & 1) || (p->flags & 0x2000) || !(p->flags & 0x4000)) continue;
        changed = 0;
        if (Sound_StepLinearRamp(&p->f88)) {
            if ((p->flags & 0x1000) && p->f88.current == 0) {
                p->flags |= 0x801;
                continue;
            }
            changed = 1;
        }
        if (Sound_StepLinearRamp(&p->f94)) changed = 1;
        if (changed) {
            v = (((p->volume * 0x40a0) >> 14) * (((p->f94.current >> 8) * 0x40a0) >> 14)) >> 7;
            v = (v * (((p->f88.current >> 8) * 0x40a0) >> 14)) >> 7;
            if (v > 127) v = 127;
            NNS_SndStrmSetVolume((SndStrm *)p->obj, gSndVolumeTenthDb[v]);
        }
        if (Sound_StepLinearRamp(&p->fa0)) {
            v = p->fa0.current >> 8;
            if (p->sound->type == 2) {
                if (v >= 64) {
                    NNS_SndStrmSetChannelPan((SndStrm *)p->obj, 0, (v - 64) << 1);
                    NNS_SndStrmSetChannelPan((SndStrm *)p->obj, 1, 127);
                } else {
                    NNS_SndStrmSetChannelPan((SndStrm *)p->obj, 0, 0);
                    NNS_SndStrmSetChannelPan((SndStrm *)p->obj, 1, v << 1);
                }
            } else NNS_SndStrmSetChannelPan((SndStrm *)p->obj, 0, v);
        }
    }
}

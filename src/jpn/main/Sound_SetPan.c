#include "../game/sound_state.h"

struct SoundStreamPlayer;
extern void Sound_FadeStreamPan(struct SoundStreamPlayer *outer, int target, unsigned short frames);
extern void NNS_SndWaveOutSetPan(WaveChannel *self, int arg);
extern void Snd_SetHandleTrackPan(SndHandle *handle, unsigned int trackMask, int pan);

int Sound_SetPan(int id, int pan, unsigned short frames) {
    SoundEntry *entry = Sound_FindEntry(id);
    int v;

    if (entry == 0) {
        return 0;
    }
    entry->pan = pan;
    if (entry->state & (SOUND_WAITING | SOUND_STARTING)) {
        return 1;
    }
    switch (SOUND_ID_KIND(entry->id)) {
    case SOUND_KIND_STREAM:
        Sound_FadeStreamPan(entry->stream, pan, frames);
        break;
    case SOUND_KIND_WAVE:
        NNS_SndWaveOutSetPan(entry->handle, pan);
        break;
    default:
        if (gSound.defs[(unsigned short)entry->id].flags & SOUND_DEF_SEPARATE_PAN) {
            v = (pan - 0x40) * 2;
            if (v < 0) {
                v = 0;
            }
            Snd_SetHandleTrackPan(&entry->sequence, 1, v);
            v = pan * 2;
            if (v > 0x7f) {
                v = 0x7f;
            }
            Snd_SetHandleTrackPan(&entry->sequence, 2, v - 0x7f);
        } else {
            Snd_SetHandleTrackPan(&entry->sequence, 0xffff, pan - 0x40);
        }
        break;
    }
    entry->appliedPan = entry->pan;
    return 1;
}

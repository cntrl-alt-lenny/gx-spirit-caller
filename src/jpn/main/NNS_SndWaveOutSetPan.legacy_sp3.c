#include "game/sound_handle.h"

extern void SND_SetChannelPan(int channels, int pan);

void NNS_SndWaveOutSetPan(WaveChannel *self, int arg) {
    if (self->active == 0) {
        return;
    }
    SND_SetChannelPan(1 << self->channel, arg);
}

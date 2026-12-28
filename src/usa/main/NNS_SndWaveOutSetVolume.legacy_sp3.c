#include "game/sound_handle.h"

extern void SND_SetChannelVolume(int channels, int volume, int z);

void NNS_SndWaveOutSetVolume(WaveChannel *self, int arg) {
    if (self->active == 0) {
        return;
    }
    SND_SetChannelVolume(1 << self->channel, arg, 0);
}

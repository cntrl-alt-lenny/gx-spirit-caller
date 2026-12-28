#include "game/sound_handle.h"

extern void SND_StopTimer(int channels, int capture, unsigned int alarms, int d);

void NNS_SndWaveOutStop(WaveChannel *self) {
    if (self->active == 0) {
        return;
    }
    SND_StopTimer(1 << self->channel, 0, 0, 0);
    self->active = 0;
}

#include "../game/sound_capture.h"
#include "../game/sound_commands.h"
#include "../game/sound_handle.h"

void NNS_SndWaveOutSetVolume(WaveChannel *self, int arg) {
    if (self->active == 0) {
        return;
    }
    SND_SetChannelVolume(1 << self->channel, arg, 0);
}

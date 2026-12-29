#include "../game/sound_commands.h"
#include "../game/sound_handle.h"

/* Keep an active channel marked as playing while its command is pending. */
int NNS_SndWaveOutIsPlaying(WaveChannel *output) {
    if (output->active == 0) {
        return 0;
    }
    if (output->commandFinished == 0) {
        if (SND_IsFinishedCommandTag(output->commandTag) == 0) {
            return 1;
        }
        output->commandFinished = 1;
    }
    if ((1 << output->channel) & SND_GetChannelStatus()) {
        return 1;
    }
    output->active = 0;
    return 0;
}

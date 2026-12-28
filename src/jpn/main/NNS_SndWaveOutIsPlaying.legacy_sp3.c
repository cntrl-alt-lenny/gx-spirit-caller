#include "game/sound_handle.h"

struct Obj {
    WaveChannel wave;
    int commandFinished;
    unsigned int commandTag;
};
extern int SND_IsFinishedCommandTag(unsigned int arg);
extern int SND_GetChannelStatus(void);

/* Keep an active channel marked as playing while its command is pending. */
int NNS_SndWaveOutIsPlaying(struct Obj *output) {
    if (output->wave.active == 0) {
        return 0;
    }
    if (output->commandFinished == 0) {
        if (SND_IsFinishedCommandTag(output->commandTag) == 0) {
            return 1;
        }
        output->commandFinished = 1;
    }
    if ((1 << output->wave.channel) & SND_GetChannelStatus()) {
        return 1;
    }
    output->wave.active = 0;
    return 0;
}

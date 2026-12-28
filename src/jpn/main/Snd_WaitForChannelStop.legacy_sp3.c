#include <nitro/snd.h>

#include "game/sound_handle.h"

typedef struct Obj {
    WaveChannel wave;
    int commandFinished;
    int tag;
} Obj;

extern int SND_GetChannelStatus(void);

void Snd_WaitForChannelStop(Obj *handle) {
    if (handle->wave.active == 0) {
        int tag;
        if (!((1 << handle->wave.channel) & SND_GetChannelStatus())) {
            return;
        }
        tag = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(tag);
        return;
    }
    if (handle->commandFinished == 0) {
        SND_WaitForCommandProc(handle->tag);
        handle->commandFinished = 1;
    }
    while ((1 << handle->wave.channel) & SND_GetChannelStatus()) {}
}

#include "../game/sound_commands.h"
#include <nitro/snd.h>

#include "../game/sound_handle.h"

void Snd_WaitForChannelStop(WaveChannel *handle) {
    if (handle->active == 0) {
        int tag;
        if (!((1 << handle->channel) & SND_GetChannelStatus())) {
            return;
        }
        tag = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(tag);
        return;
    }
    if (handle->commandFinished == 0) {
        SND_WaitForCommandProc(handle->commandTag);
        handle->commandFinished = 1;
    }
    while ((1 << handle->channel) & SND_GetChannelStatus()) {}
}

#include "../game/sound_player_data.h"
#include "game/stream_command.h"
#include <nitro/os_irq.h>
#include <nnsys/fnd.h>

typedef int OSIntrMode;

void FreeCommandBuffer(struct StreamCommand *buffer) {
    OSIntrMode old = OS_DisableIrq();
    NNS_FndAppendListObject(gSndStreamFreeCommandBuffers, buffer);
    OS_RestoreIrq(old);
}

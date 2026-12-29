#include "../game/sound_commands.h"

extern int DC_InvalidateRange(int p, int k);
#include "../game/sound_shared_work.h"

unsigned int SNDi_GetFinishedCommandTag(void) {
    DC_InvalidateRange((int)gSndSharedWork, 4);
    return gSndSharedWork->finishedTag;
}

/* Mb_StartParent: for a caller that has started the wireless library itself. */
#include "../game/download_play.h"

int Mb_StartParent(int channel) {
    gMbWork->isLibraryKept = 1;
    return Mb_InitParentSession(channel);
}

#include "../game/download_play.h"

/* Notify the callback even when there is no child record to update. */
void Mb_SetChildState(int child, int state, void *data) {
    if (Mb_IsValidChildId(child)) {
        gMbWork->childStates[child - 1] = state;
    }
    Mb_NotifyChildEvent(child, state, data);
}

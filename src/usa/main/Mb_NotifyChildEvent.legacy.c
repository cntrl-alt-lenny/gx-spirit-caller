#include "../game/download_play.h"

/* Tells the program's callback, if it has one, what happened to a child. */
void Mb_NotifyChildEvent(int child, int state, void *data) {
    MbChildEventCallback callback = gMbWork->childEventCallback;

    if (callback == 0) {
        return;
    }
    callback(child, state, data);
}

#include "../game/cps.h"
#include "../game/thread_ops.h"
#include <nitro/os_thread.h>

/* Takes a thread out of the list of all threads. It must be in the list: that is not checked. */
void OSi_RemoveThreadFromList(OSThread *thread) {
    OSThread *cur;
    OSThread *prev = NULL;

    cur = gOsThreadInfo.list;
    while (cur != NULL && cur != thread) {
        prev = cur;
        cur = cur->nextInList;
    }
    if (prev == NULL) {
        gOsThreadInfo.list = thread->nextInList;
    } else {
        prev->nextInList = thread->nextInList;
    }
}

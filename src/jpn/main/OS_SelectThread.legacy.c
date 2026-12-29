#include <nitro/os_thread.h>

extern OSThreadInfo gOsThreadInfo;

OSThread *OS_SelectThread(void) {
    OSThread *thread = gOsThreadInfo.list;

    while (thread != 0 && thread->state != OS_THREAD_READY) {
        thread = thread->nextInList;
    }
    return thread;
}

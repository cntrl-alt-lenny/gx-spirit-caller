#include <nitro/os_thread.h>

void OS_InitMutex(OSMutex *p) {
    ((volatile OSMutex *)p)->waiting.tail = 0;
    p->waiting.head = ((volatile OSMutex *)p)->waiting.tail;
    p->thread = 0;
    p->count = 0;
}

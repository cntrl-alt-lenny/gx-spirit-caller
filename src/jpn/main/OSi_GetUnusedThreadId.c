#include "../game/thread_ops.h"

extern unsigned int gOsLastThreadId;

unsigned int OSi_GetUnusedThreadId(void) {
    return ++gOsLastThreadId;
}

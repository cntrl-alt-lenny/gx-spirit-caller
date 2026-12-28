#ifndef GAME_CAPTURE_THREAD_H_
#define GAME_CAPTURE_THREAD_H_

#include <nitro/os_thread.h>

typedef struct {
    OSThread thread;
    unsigned char stack[0x400];    /* 0x0c0 */
} data_021a5340_t;
extern data_021a5340_t gSndCaptureThread;

#endif

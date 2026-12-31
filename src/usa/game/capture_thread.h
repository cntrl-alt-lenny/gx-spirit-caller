#ifndef GAME_CAPTURE_THREAD_H_
#define GAME_CAPTURE_THREAD_H_

#include <nitro/os_thread.h>

typedef struct {
    OSThread thread;
    u32 stack[0x400 / sizeof(u32)];    /* 0x0c0 */
} SoundCaptureThread;
extern SoundCaptureThread gSndCaptureThread;

#endif

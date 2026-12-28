#include <nitro/os_thread.h>

/* The thread of the sound capture, and its stack below gSndArcCurrent: Snd_StartCaptureThread passes
 * the address of that variable as the top and 0x400 as the size. */
typedef struct {
    OSThread thread;
    unsigned char stack[0x400];    /* 0x0c0 */
} data_021a5340_t;

data_021a5340_t gSndCaptureThread;

#include "../game/message_queues.h"

/* Snd_RunCaptureThread: message-pump loop on the global gSndCaptureMessageQueue queue.
 * Blocking-receive each message (a dispatch record pointer), run its two
 * setup calls, then invoke its vtable's handler with a 5th stack arg.
 * Never returns except on an unexpected NULL message.
 */

#include <nitro/os_sync.h>

typedef struct {
    void *f_0;
    int f_4;
    char _pad8[4];
    int f_c;
    int f_10;
} msg_t;

typedef struct {
    char _pad0[8];
    int f_8;
    char _pad_c[0x34 - 0xc];
    int (*f_34)(int, int, int, int, int);
    int f_38;
} vtable_t;

extern void DC_InvalidateRange(int a, int b);

void Snd_RunCaptureThread(void) {
    void *msg;
    for (;;) {
        OS_ReceiveMessage(&gSndCaptureMessageQueue, &msg, 1);
        msg_t *m = msg;
        if (m == 0) {
            return;
        }
        DC_InvalidateRange(m->f_c, m->f_4);
        DC_InvalidateRange(m->f_10, m->f_4);
        vtable_t *vt = m->f_0;
        vt->f_34(m->f_c, m->f_10, m->f_4, vt->f_8, vt->f_38);
    }
}

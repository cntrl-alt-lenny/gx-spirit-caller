/* dt_rst: p = find_socket(?, ?); if !p return; OS_YieldThread();
 * p->f8 = 0; if ((unsigned)(p->f4 - 1) > 1) return; p->f4 = 0;
 * OS_WakeupThreadDirect(p->f0). */

#include <nitro/os_sync.h>

typedef struct Node {
    void         *f0;       /* +0x0 (arg to OS_WakeupThreadDirect) */
    int           f4;       /* +0x4 (ldr/str, range-guarded) */
    unsigned char f8;       /* +0x8 (strb = 0) */
} Node;

extern Node *find_socket(int a, int b);

void dt_rst(int a, int b) {
    Node *p = find_socket(a, b);
    if (p == 0)
        return;
    OS_YieldThread();
    p->f8 = 0;
    if ((unsigned)(p->f4 - 1) > 1)
        return;
    p->f4 = 0;
    OS_WakeupThreadDirect(p->f0);
}

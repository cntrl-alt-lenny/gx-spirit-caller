/* func_02037918: set a status bit, dispatch a timed/queued worker with
 * a function-pointer callback, then poke a second routine; return the
 * manager pointer.
 *
 *   ldrh r1,[r3,#0x12]; orr r1,r1,#2; strh r1,[r3,#0x12]  -> mgr->f12 |= 2
 *   OS_CreateThread(&data_0219b3b0, func_020398cc, 0, a+b, b, c)
 *   OS_WakeupThreadDirect(&data_0219b3b0)
 *   return &data_0219b3b0
 */

#include <nitro/os_sync.h>

typedef struct {
    char           _pad_00[0x12];
    unsigned short f12;   /* +0x12 */
} Mgr;

typedef void (*Cb)(void);

extern Mgr data_0219b200;
extern int data_0219b3b0;   /* opaque handle object; address is passed */
extern void func_020398cc(void);

int *func_02037918(int a, int b, int c) {
    data_0219b200.f12 |= 2;
    OS_CreateThread(&data_0219b3b0, func_020398cc, 0, a + b, b, c);
    OS_WakeupThreadDirect(&data_0219b3b0);
    return &data_0219b3b0;
}

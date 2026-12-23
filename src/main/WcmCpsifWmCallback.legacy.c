/* WcmCpsifWmCallback: event handler. If e->type==0x12: store e->val (u16) to
 * data_021a0890+0x24, and if e->val==0 call WCMi_ResetKeepAliveAlarm; then always
 * call OS_WakeupThread(data_021a0894). Style A epilogue with sub-sp, push
 * {lr} -> `.legacy.c` (mwcc 1.2/sp2p3). e->val is RELOADED after the
 * store (asm ldrh twice) -> referenced as two distinct member reads. */

#include <nitro/os_sync.h>

typedef struct {
    unsigned short type;          /* +0x0 */
    unsigned short val;          /* +0x2 */
} evt_c9f0_t;

typedef struct {
    char _pad[0x24];
    int  f24;                    /* +0x24 */
} data_021a0890_t;

extern data_021a0890_t data_021a0890;
extern char data_021a0894[];
extern void WCMi_ResetKeepAliveAlarm(void);

void WcmCpsifWmCallback(evt_c9f0_t *e) {
    if (e->type != 0x12) return;
    data_021a0890.f24 = e->val;
    if (e->val == 0) {
        WCMi_ResetKeepAliveAlarm();
    }
    OS_WakeupThread(data_021a0894);
}

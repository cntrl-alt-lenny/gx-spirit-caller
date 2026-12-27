/* SOCLi_CloseCallBack: conditionally runs a 4-call teardown sequence when
 * inner->f73 (a byte mode tag) is 0 or 4, always clears bits 0x6 of
 * inner->f70, dispatches SOCLi_SendCommandPacket with a mode-selected pointer,
 * runs an IRQ-guarded pair of calls, then sets bit 0x20 of f70.
 */
#include <nitro/cps_soc.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

typedef struct {
    char _pad0[0x64];
    void *f64;
    void *f68;
    char _pad6c[0x70 - 0x6c];
    short f70;
    char _pad72[0x73 - 0x72];
    signed char f73;
} Inner0206ddc0;

extern void CPS_TcpShutdown(void);
extern void CPS_TcpClose(void);
extern int SOCLi_SendCommandPacket(void *pipe, void *packet);
extern int func_0206e4dc(void *a);
extern void func_0206e4f4(void *a);

int SOCLi_CloseCallBack(void *arg0) {
    Inner0206ddc0 *r4 = *(Inner0206ddc0 **)((char *)arg0 + 4);
    int flag = 1;
    signed char v;
    int saved;

    v = r4->f73;
    if (v != 0) {
        if (v != 4) {
            flag = 0;
        }
    }
    if (flag != 0) {
        OS_JoinThread((char *)r4->f68 + 0x20);
        CPS_TcpShutdown();
        CPS_TcpClose();
        CPS_SocRelease();
    }
    CPS_SocUnRegister();
    r4->f70 &= ~0x6;
    SOCLi_SendCommandPacket(r4->f73 == 2 ? r4->f68 : r4->f64, 0);
    saved = OS_DisableIrq();
    func_0206e4dc(r4);
    func_0206e4f4(r4);
    OS_RestoreIrq(saved);
    r4->f70 |= 0x20;
    return 0;
}

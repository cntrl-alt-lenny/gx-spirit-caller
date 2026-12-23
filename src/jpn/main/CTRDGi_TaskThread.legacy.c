/* CTRDGi_TaskThread: message loop of the thread that CTRDGi_InitTaskThread creates
 * (through OS_CreateThread).
 *
 * msg is volatile because another thread fills it in: the loop sleeps in
 * OS_SleepThread(0) while it is null, and nothing in that wait stores it. The
 * original re-reads it for the copy straight after the test. The sibling loops
 * func_020a5828 and func_020a55c8 wait on a volatile list head the same way. */
#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

typedef struct Msg {
    int (*fn0)(struct Msg *);
    void (*fn1)(struct Msg *);
    int result;
    int pad[6];
} Msg;

typedef struct Ctx {
    char pad[0xc0];
    Msg *volatile msg;
} Ctx;

typedef struct Flags {
    char pad[0x22];
    char flag;
} Flags;

extern Flags data_021a9a2c;
extern int data_021a9a28;

void CTRDGi_TaskThread(Ctx *ctx)
{
    Msg m;
    int irq;
    for (;;) {
        MI_CpuFill8(&m, 0, 0x24);
        irq = OS_DisableIrq();
        while (ctx->msg == 0) {
            OS_SleepThread(0);
        }
        m = *ctx->msg;
        OS_RestoreIrq(irq);
        if (m.fn0 != 0) {
            m.result = m.fn0(&m);
        }
        irq = OS_DisableIrq();
        data_021a9a2c.flag = 0;
        if (m.fn1 != 0) {
            m.fn1(&m);
        }
        if (data_021a9a28 == 0) break;
        ctx->msg = 0;
        OS_RestoreIrq(irq);
    }
    OS_ExitThread();
}

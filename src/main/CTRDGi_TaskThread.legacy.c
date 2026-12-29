/* Keep the message volatile because another thread can change it. */
#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

typedef struct Msg {
    int (*fn0)(struct Msg *);
    void (*fn1)(struct Msg *);
    int result;
    int pad[6];
} Msg;

typedef struct CartridgeTaskThread {
    char pad[0xc0];
    Msg *volatile msg;
} CartridgeTaskThread;

typedef struct Flags {
    char pad[0x22];
    char flag;
} Flags;

extern Flags gCtrdgTaskInfo;
extern int gCtrdgTaskThread;

void CTRDGi_TaskThread(void *arg) {
    CartridgeTaskThread *ctx = arg;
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
        gCtrdgTaskInfo.flag = 0;
        if (m.fn1 != 0) {
            m.fn1(&m);
        }
        if (gCtrdgTaskThread == 0) {
            break;
        }
        ctx->msg = 0;
        OS_RestoreIrq(irq);
    }
    OS_ExitThread();
}

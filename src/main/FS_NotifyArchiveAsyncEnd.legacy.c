#include <nitro/fs_inner.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern int FSi_NextCommand(void *self);
extern void FSi_ExecuteAsyncCommand(int self);

void FS_NotifyArchiveAsyncEnd(void *self, int param2) {
    int flags = *(volatile int *)((char *)self + 0x1c);
    if ((flags & 0x100) != 0) {
        int f2 = *(volatile int *)((char *)self + 0x1c);
        void *obj = *(void **)((char *)self + 0x24);
        f2 &= ~0x100;
        *(int *)((char *)self + 0x1c) = f2;
        FSi_ReleaseCommand(obj, param2);
        {
            int ret = FSi_NextCommand(self);
            if (ret == 0) {
                return;
            }
            FSi_ExecuteAsyncCommand(ret);
        }
    } else {
        void *obj = *(void **)((char *)self + 0x24);
        int state = OS_DisableIrq();
        *(int *)((char *)obj + 0x14) = param2;
        {
            int f2 = *(int *)((char *)self + 0x1c);
            f2 &= ~0x200;
            *(int *)((char *)self + 0x1c) = f2;
        }
        OS_WakeupThread((char *)self + 0xc);
        OS_RestoreIrq(state);
    }
}
